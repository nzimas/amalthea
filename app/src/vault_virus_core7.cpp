// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae10_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(r4)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae41:;goto L2ae43;
L202ae41:;goto L2ae4a;
L302ae41:;goto L2ae51;
L402ae41:;goto L2ae58;
L502ae41:;goto L2ae5f;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae17_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(r4)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae41:;goto L2ae43;
L202ae41:;goto L2ae4a;
L302ae41:;goto L2ae51;
L402ae41:;goto L2ae58;
L502ae41:;goto L2ae5f;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae1e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(r4)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae41:;goto L2ae43;
L202ae41:;goto L2ae4a;
L302ae41:;goto L2ae51;
L402ae41:;goto L2ae58;
L502ae41:;goto L2ae5f;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae25_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(r4)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae41:;goto L2ae43;
L202ae41:;goto L2ae4a;
L302ae41:;goto L2ae51;
L402ae41:;goto L2ae58;
L502ae41:;goto L2ae5f;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae2c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(r4)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae41:;goto L2ae43;
L202ae41:;goto L2ae4a;
L302ae41:;goto L2ae51;
L402ae41:;goto L2ae58;
L502ae41:;goto L2ae5f;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae33_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae41:;goto L2ae43;
L202ae41:;goto L2ae4a;
L302ae41:;goto L2ae51;
L402ae41:;goto L2ae58;
L502ae41:;goto L2ae5f;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae43_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae4a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae51_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae58_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae5f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=lim(a);int t2=lim(a);u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae66_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae76_1(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r2=(175278)&0xffffff;}
{y1=8323072;}
{x1=0;}
{S.ret=0x2ae7c;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}r2=((int)t1)&0xffffff;}
{r5=(16)&0xffffff;}

{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r5;int t2=x1,t3=x0;r5=(r5+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r5;int t2=x1,t3=x0;r5=(r5+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=sx(r1);X[tox(r5)]=t1;}
{int t1=sx(r0);X[toy(r5)]=t1;}
{SPILL;f_2abfb_1(S);FILL;}
{r5=(18)&0xffffff;}
{int t1=Y[0x12];r0=(t1)&0xffffff;}


{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae76_2(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r2=(175278)&0xffffff;}
{y1=8323072;}
{x1=0;}
{S.ret=0x2ae7c;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}r2=((int)t1)&0xffffff;}
{r5=(16)&0xffffff;}

{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r5;int t2=x1,t3=x0;r5=(r5+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r5;int t2=x1,t3=x0;r5=(r5+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=sx(r1);X[tox(r5)]=t1;}
{int t1=sx(r0);X[toy(r5)]=t1;}
{SPILL;f_2abfb_2(S);FILL;}
{r5=(18)&0xffffff;}
{int t1=Y[0x12];r0=(t1)&0xffffff;}


{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae95_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc2aeb2=0;int lc28594=0;
goto L2ae95;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ae95_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc2aeb2=0;int lc28594=0;
goto L2ae95;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aeda_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2aeda;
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
L2aeda:;
{x0=327680;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x46)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{a=0;fz=fe=0;fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
for(int q=48;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
{int t1=x1;y0=t1;}
{SPILL;f_2aef5_1(S);FILL;}
goto L28527;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aef5_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(187934)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*512<<9),&a);fz=fe=a;}
{x0=187954;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;S.over[34]=t1&0xffffff;X[0x2ae0f]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;S.over[35]=t1&0xffffff;X[0x2ae42]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;X[0x925]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af0c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc2aeb2=0;int lc28594=0;
goto L2af0c;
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
L2af0c:;{SPILL;f_13b_2(S);FILL;}
{r2=(2344)&0xffffff;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L2af15;
{int t1=X[atx(r2)],t2=X[aty(r2)];x1=t1;x0=t2;}
L2af15:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x49)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x49)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2ae95;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af1f_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x48)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x47)&0xffffff;}X[tox(t2)]=t1;}
goto L2af24;
L2af24:;{u32 t1=r1;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=(i64)(8388607)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x48)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x48)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af24_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=(i64)(8388607)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x48)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x48)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af31_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{x0=7864320;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af3b_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=5242880;}
{a=-((i64)y0*x0<<9);fv=0;fz=fe=a;y0=-8388608;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x47)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af42_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2af42;
L29696:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L2af42:;{n1=(110)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
goto L29696;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af46(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2af54=0;
{r0=(187694)&0xffffff;}
{a=0;fz=fe=0;fv=0;n0=(15)&0xffffff;}
{x0=608;}
{int t1=x0;X[0x883]=t1;}
{int t1=lim(a);X[0x2eede]=t1;}
{int t1=lim(a);X[0x885]=t1;}
{int t1=lim(a);Y[0x888]=t1;}
{x1=-65536;}
lc2af54=16;if(!lc2af54)goto L2af59;
L2af56:;{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{r0=(r0+n0)&0xffffff;} E2af54:if(--lc2af54>0)goto L2af56;
L2af59:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af5a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2afc7=0;
goto L2af5a;
L128:;SPILL;return;
L28537:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2caee]=t1;}
SPILL;return;
L2af5a:;{u32 t1=r1;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(75)&0xffffff;}
if(fz==0)goto L128;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}r0=((int)t1)&0xffffff;}
{n0=(3)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r5=((int)t1)&0xffffff;}
{S.ret=0x2af69;SPILL;f_23e_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[0x2de6a]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(2343)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=lim(a);y1=t1;}
{n5=(128)&0xffffff;}
{m5=(1023)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r2;int t2=x1,t3=x0;r2=(r2-1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r1;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{r6=(2944)&0xffffff;}
{r5=modu(r5,sx(n5),0x3ff);}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{r5=modu(r5,-sx(n5),0x3ff);}
{SPILL;f_2afd5_5(S);FILL;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x2de6a];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{n5=(128)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{r6=(2944)&0xffffff;}
{r5=modu(r5,sx(n5),0x3ff);}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{r5=modu(r5,-sx(n5),0x3ff);}
{SPILL;f_2b002_5(S);FILL;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{b=(i64)(1024)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);n5=(t1)&0xffffff;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}

{int t1=lim(b);x1=t1;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;r5=(t1)&0xffffff;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2afbd;
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L2afbd:;{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=1048576;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;n5=(8)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{a=0;fz=fe=0;fv=0;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;b=(i64)(t2)<<32;}
lc2afc7=256;if(!lc2afc7)goto L2afcb;
L2afc9:;{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;} E2afc7:if(--lc2afc7>0)goto L2afc9;
L2afcb:;{x1=256;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];y1=t1;}
goto L28537;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2af5a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2afc7=0;
goto L2af5a;
L128:;SPILL;return;
L28537:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2caee]=t1;}
SPILL;return;
L2af5a:;{u32 t1=r1;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(75)&0xffffff;}
if(fz==0)goto L128;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}r0=((int)t1)&0xffffff;}
{n0=(3)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r5=((int)t1)&0xffffff;}
{S.ret=0x2af69;SPILL;f_23e_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[0x2de6a]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(2343)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=lim(a);y1=t1;}
{n5=(128)&0xffffff;}
{m5=(1023)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r2;int t2=x1,t3=x0;r2=(r2-1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r1;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{r6=(2944)&0xffffff;}
{r5=modu(r5,sx(n5),0x3ff);}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{r5=modu(r5,-sx(n5),0x3ff);}
{SPILL;f_2afd5_9(S);FILL;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x2de6a];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{n5=(128)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{r6=(2944)&0xffffff;}
{r5=modu(r5,sx(n5),0x3ff);}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{r5=modu(r5,-sx(n5),0x3ff);}
{SPILL;f_2b002_9(S);FILL;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{b=(i64)(1024)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);n5=(t1)&0xffffff;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}

{int t1=lim(b);x1=t1;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;r5=(t1)&0xffffff;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2afbd;
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L2afbd:;{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=1048576;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;n5=(8)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{a=0;fz=fe=0;fv=0;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;b=(i64)(t2)<<32;}
lc2afc7=256;if(!lc2afc7)goto L2afcb;
L2afc9:;{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;} E2afc7:if(--lc2afc7>0)goto L2afc9;
L2afcb:;{x1=256;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];y1=t1;}
goto L28537;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.n5=n5;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;n5=S.n5;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2afd5_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 n5=S.n5;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2afea=0;
{{i64 s=b;int n=13;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=13;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);X[tox(r2)]=t1;}
{int t1=X[atx(r2)],t2=X[aty(r2)];y1=t1;y0=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}

{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n5=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}


{r5=modu(r5,sx(n5),0x3ff);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);x0=t2;}
{int t1=sx(b>>8);a=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
lc2afea=127;if(!lc2afea)goto L2aff8;
L2afec:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=X[atx(r6)];int t2=lim(a);x1=t1;y1=t2;}
{int t1=sx(b>>32);a=((i64)x1<<32);n5=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r2=(r2-1)&0xffffff;r5=modu(r5,sx(n5),0x3ff);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{int t1=sx(b>>8);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r6;int t3=x0;r6=modu(r6,sx(1),0x7f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;} E2afea:if(--lc2afea>0)goto L2afec;
L2aff8:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=X[atx(r6)];int t2=lim(a);x1=t1;y1=t2;}
{a=((i64)x1<<32);}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(r5)]=t3;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=b;int n=13;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.n5=n5;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;n5=S.n5;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2afd5_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 n5=S.n5;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2afea=0;
{{i64 s=b;int n=13;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=13;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);X[tox(r2)]=t1;}
{int t1=X[atx(r2)],t2=X[aty(r2)];y1=t1;y0=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}

{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n5=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}


{r5=modu(r5,sx(n5),0x3ff);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);x0=t2;}
{int t1=sx(b>>8);a=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
lc2afea=127;if(!lc2afea)goto L2aff8;
L2afec:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=X[atx(r6)];int t2=lim(a);x1=t1;y1=t2;}
{int t1=sx(b>>32);a=((i64)x1<<32);n5=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r2=(r2-1)&0xffffff;r5=modu(r5,sx(n5),0x3ff);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{int t1=sx(b>>8);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r6;int t3=x0;r6=agu(r6,sx(1),m6);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;} E2afea:if(--lc2afea>0)goto L2afec;
L2aff8:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=X[atx(r6)];int t2=lim(a);x1=t1;y1=t2;}
{a=((i64)x1<<32);}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(r5)]=t3;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=b;int n=13;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.n5=n5;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;n5=S.n5;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b002_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 n5=S.n5;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b017=0;
{{i64 s=b;int n=13;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=13;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);X[tox(r2)]=t1;}
{int t1=X[atx(r2)],t2=X[aty(r2)];y1=t1;y0=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}

{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n5=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}


{r5=modu(r5,sx(n5),0x3ff);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);x0=t2;}
{int t1=sx(b>>8);a=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
lc2b017=127;if(!lc2b017)goto L2b025;
L2b019:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);int t2=X[aty(r6)];x1=t1;y1=t2;}
{int t1=sx(b>>32);a=((i64)y1<<32);n5=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r2=(r2-1)&0xffffff;r5=modu(r5,sx(n5),0x3ff);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{int t1=sx(b>>8);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t2;}
{int t1=y0;int t2=lim(a);u32 t3=r6;r6=modu(r6,sx(1),0x7f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;X[toy(t3)]=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;y0=t3;} E2b017:if(--lc2b017>0)goto L2b019;
L2b025:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=lim(a);int t2=X[aty(r6)];x1=t1;y1=t2;}
{a=((i64)y1<<32);}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;X[toy(r5)]=t3;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{{i64 s=b;int n=13;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.n5=n5;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;n5=S.n5;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b002_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 n5=S.n5;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b017=0;
{{i64 s=b;int n=13;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=13;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);X[tox(r2)]=t1;}
{int t1=X[atx(r2)],t2=X[aty(r2)];y1=t1;y0=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}

{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n5=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}


{r5=modu(r5,sx(n5),0x3ff);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);x0=t2;}
{int t1=sx(b>>8);a=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
lc2b017=127;if(!lc2b017)goto L2b025;
L2b019:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);int t2=X[aty(r6)];x1=t1;y1=t2;}
{int t1=sx(b>>32);a=((i64)y1<<32);n5=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r2=(r2-1)&0xffffff;r5=modu(r5,sx(n5),0x3ff);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{int t1=sx(b>>8);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x3ff);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t2;}
{int t1=y0;int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;X[toy(t3)]=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(n5),0x3ff);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;y0=t3;} E2b017:if(--lc2b017>0)goto L2b019;
L2b025:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=lim(a);int t2=X[aty(r6)];x1=t1;y1=t2;}
{a=((i64)y1<<32);}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;X[toy(r5)]=t3;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{{i64 s=b;int n=13;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b02f_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2b045=0;int lc28594=0;int lc2923b=0;
goto L2b02f;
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
L2b02f:;{u32 t1=r4;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2b040;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];fz=fe=a;fv=0;y1=t1;}
if(fz==0){SPILL;f_28530_1(S);FILL;}
SPILL;return;
L2b040:;{r2=(187958)&0xffffff;}
{n2=(13)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc2b045=4;if(!lc2b045)goto L2b04e;
L2b047:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2b04d;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r0=r2;}
L2b04d:;{r2=(r2+n2)&0xffffff;} E2b045:if(--lc2b045>0)goto L2b047;
L2b04e:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x4e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc19];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x4e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];y1=t1;}
goto L28530;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b02f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2b045=0;int lc28594=0;int lc2923b=0;
goto L2b02f;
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
L2b02f:;{u32 t1=r4;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2b040;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];fz=fe=a;fv=0;y1=t1;}
if(fz==0){SPILL;f_28530_2(S);FILL;}
SPILL;return;
L2b040:;{r2=(187958)&0xffffff;}
{n2=(13)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc2b045=4;if(!lc2b045)goto L2b04e;
L2b047:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2b04d;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r0=r2;}
L2b04d:;{r2=(r2+n2)&0xffffff;} E2b045:if(--lc2b045>0)goto L2b047;
L2b04e:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x4e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc19];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x4e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];y1=t1;}
goto L28530;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b03f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b066_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x4f)&0xffffff;}X[tox(t2)]=t1;}
goto L2b06e;
L2b06e:;{u32 t1=r1;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=(i64)(8388607)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x50)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x50)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b06e_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=(i64)(8388607)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x50)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x50)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b07b_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{x0=8192000;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x4f)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b083_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2b045=0;int lc28594=0;int lc2923b=0;
goto L2b083;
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
L2b02f:;{u32 t1=r4;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2b040;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];fz=fe=a;fv=0;y1=t1;}
if(fz==0){SPILL;f_28530_2(S);FILL;}
SPILL;return;
L2b040:;{r2=(187958)&0xffffff;}
{n2=(13)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc2b045=4;if(!lc2b045)goto L2b04e;
L2b047:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2b04d;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r0=r2;}
L2b04d:;{r2=(r2+n2)&0xffffff;} E2b045:if(--lc2b045>0)goto L2b047;
L2b04e:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x4e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc19];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x4e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2de6b];y1=t1;}
goto L28530;
L2b083:;{SPILL;f_13b_2(S);FILL;}
{r2=(2344)&0xffffff;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L2b08c;
{int t1=X[atx(r2)],t2=X[aty(r2)];x1=t1;x0=t2;}
L2b08c:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x51)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x51)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2b02f;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b096_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b096;
L29696:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L2b096:;{n1=(118)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
goto L29696;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b09a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b09a;
L128:;SPILL;return;
L296b4:;
{a=((i64)y0<<32);x0=393216;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=262144;}
if((fz<0)==fv)goto L296c3;
{b=(i64)(183408)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}

{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L296c3:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-65536;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{x0=169399;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b09a:;
{n1=(118)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
goto L296b4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b09f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b0a7=0;int lc2b0b4=0;
{x0=-8388608;}
{b=-((i64)x0*512<<9);fv=0;fz=fe=b;}
{a=0;fz=fe=0;fv=0;r0=(229376)&0xffffff;}
{int t1=lim(b);Y[0x925]=t1;}
{x0=8192;}
lc2b0a7=x0&0xffffff;if(!lc2b0a7)goto L2b0aa;
L2b0a9:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2b0a7:if(--lc2b0a7>0)goto L2b0a9;
L2b0aa:;{r0=(187958)&0xffffff;}
{a=0;fz=fe=0;fv=0;n0=(13)&0xffffff;}
{x1=-65536;}
{int t1=lim(a);X[0x2ee06]=t1;}
{int t1=lim(a);X[0x88d]=t1;}
{int t1=lim(a);Y[0x890]=t1;}
lc2b0b4=4;if(!lc2b0b4)goto L2b0b9;
L2b0b6:;{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{r0=(r0+n0)&0xffffff;} E2b0b4:if(--lc2b0b4>0)goto L2b0b6;
L2b0b9:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b0ba_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b0ba;
L128:;SPILL;return;
L2b0ba:;{int t1=Y[0x938];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{int v=S.pread(0xfffff4);fc=v>>0&1;}
if(!fc)goto L128;
{int t1=X[0x936];b=(i64)(t1)<<32;}
{int t1=Y[0x936];a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=229376;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);Y[0x936]=t1;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L2b2a3;
{r0=(2347)&0xffffff;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{r1=(2350)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{S.ret=0x2b0d9;SPILL;f_23e_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;Y[0xd]=t1;}
{r6=(2816)&0xffffff;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{r2=(2342)&0xffffff;}
{int t1=lim(a);y1=t1;}
{n5=(128)&0xffffff;}
{m5=(32767)&0xffffff;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=Y[0x935];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=Y[0x937];y0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=Y[0x936];x1=t1;}
{int t1=Y[0x93b];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{r0=(2354)&0xffffff;}
{r1=(2367)&0xffffff;}
{SPILL;f_2b156_10(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x932]=t1;Y[0x932]=t2;}
{r6=(2944)&0xffffff;}
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{int t1=Y[0x937];y0=t1;}
{int t1=Y[0x936];x1=t1;}
{int t1=Y[0x93b];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{r0=(2355)&0xffffff;}
{r1=(2369)&0xffffff;}
{SPILL;f_2b156_10(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x933]=t1;Y[0x933]=t2;}
{b=0;fz=fe=0;fv=0;n5=(128)&0xffffff;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=lim(b);Y[0x93c]=t1;}
{r5=modu(r5,-sx(n5),0x7fff);}
{int t1=sx(r5);Y[0x934]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=X[0x939];r1=(t1)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b121;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2b121:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b127;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b127:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}

{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188012)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{r0=(2816)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188013)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
L2b142:;{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
{x0=6553600;}
{int t1=Y[0x935];a=(i64)(t1)<<32;}
{int t1=X[0x2dead];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=Y[0x938];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x93e];y1=t1;}
{int t1=lim(a);Y[0x938]=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_28537_1(S);FILL;}
SPILL;return;
L2b2a3:;{r2=(2342)&0xffffff;}
{n5=(128)&0xffffff;}
{m5=(32767)&0xffffff;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=Y[0x935];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)-1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=0;}
{int t1=Y[0x937];y0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=Y[0x936];a=(i64)(t1)<<32;}
{r0=(2354)&0xffffff;}
{r1=(2367)&0xffffff;}
{int t1=X[0x2deb2];r6=(t1)&0xffffff;}
{m6=(32767)&0xffffff;}
{SPILL;f_2b2f9_3(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x932]=t1;Y[0x932]=t2;}
{int t1=sx(r6);X[0x2deb2]=t1;}
{m6=(127)&0xffffff;}
{b=0;fz=fe=0;fv=0;n5=(128)&0xffffff;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=lim(b);Y[0x93c]=t1;}
{r5=modu(r5,-sx(n5),0x7fff);}
{int t1=sx(r5);Y[0x934]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{SPILL;f_2b378_1(S);FILL;}
{int t1=X[0x939];r1=(t1)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b2d6;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2b2d6:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b2dc;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b2dc:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}

{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188012)&0xffffff;}
{SPILL;f_2a83c(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188013)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
goto L2b142;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b0ba_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b0ba;
L128:;SPILL;return;
L2b0ba:;{int t1=Y[0x938];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{int v=S.pread(0xfffff4);fc=v>>0&1;}
if(!fc)goto L128;
{int t1=X[0x936];b=(i64)(t1)<<32;}
{int t1=Y[0x936];a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=229376;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);Y[0x936]=t1;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L2b2a3;
{r0=(2347)&0xffffff;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{r1=(2350)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{S.ret=0x2b0d9;SPILL;f_23e_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;Y[0xd]=t1;}
{r6=(2816)&0xffffff;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{r2=(2342)&0xffffff;}
{int t1=lim(a);y1=t1;}
{n5=(128)&0xffffff;}
{m5=(32767)&0xffffff;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=Y[0x935];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=Y[0x937];y0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=Y[0x936];x1=t1;}
{int t1=Y[0x93b];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{r0=(2354)&0xffffff;}
{r1=(2367)&0xffffff;}
{SPILL;f_2b156_8(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x932]=t1;Y[0x932]=t2;}
{r6=(2944)&0xffffff;}
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{int t1=Y[0x937];y0=t1;}
{int t1=Y[0x936];x1=t1;}
{int t1=Y[0x93b];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{r0=(2355)&0xffffff;}
{r1=(2369)&0xffffff;}
{SPILL;f_2b156_8(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x933]=t1;Y[0x933]=t2;}
{b=0;fz=fe=0;fv=0;n5=(128)&0xffffff;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=lim(b);Y[0x93c]=t1;}
{r5=modu(r5,-sx(n5),0x7fff);}
{int t1=sx(r5);Y[0x934]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=X[0x939];r1=(t1)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b121;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2b121:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b127;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b127:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}

{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188012)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{r0=(2816)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188013)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
L2b142:;{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
{x0=6553600;}
{int t1=Y[0x935];a=(i64)(t1)<<32;}
{int t1=X[0x2dead];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=Y[0x938];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x93e];y1=t1;}
{int t1=lim(a);Y[0x938]=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_28537_1(S);FILL;}
SPILL;return;
L2b2a3:;{r2=(2342)&0xffffff;}
{n5=(128)&0xffffff;}
{m5=(32767)&0xffffff;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=Y[0x935];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)-1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=0;}
{int t1=Y[0x937];y0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=Y[0x936];a=(i64)(t1)<<32;}
{r0=(2354)&0xffffff;}
{r1=(2367)&0xffffff;}
{int t1=X[0x2deb2];r6=(t1)&0xffffff;}
{m6=(32767)&0xffffff;}
{SPILL;f_2b2f9_3(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x932]=t1;Y[0x932]=t2;}
{int t1=sx(r6);X[0x2deb2]=t1;}
{m6=(127)&0xffffff;}
{b=0;fz=fe=0;fv=0;n5=(128)&0xffffff;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=lim(b);Y[0x93c]=t1;}
{r5=modu(r5,-sx(n5),0x7fff);}
{int t1=sx(r5);Y[0x934]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{SPILL;f_2b378_1(S);FILL;}
{int t1=X[0x939];r1=(t1)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b2d6;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2b2d6:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b2dc;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b2dc:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}

{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188012)&0xffffff;}
{SPILL;f_2a83c(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188013)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
goto L2b142;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b0d2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b0d2;
L128:;SPILL;return;
L2b0d2:;{r0=(2347)&0xffffff;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{r1=(2350)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{S.ret=0x2b0d9;SPILL;f_23e_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;Y[0xd]=t1;}
{r6=(2816)&0xffffff;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{r2=(2342)&0xffffff;}
{int t1=lim(a);y1=t1;}
{n5=(128)&0xffffff;}
{m5=(32767)&0xffffff;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=Y[0x935];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=Y[0x937];y0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=Y[0x936];x1=t1;}
{int t1=Y[0x93b];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{r0=(2354)&0xffffff;}
{r1=(2367)&0xffffff;}
{SPILL;f_2b156_8(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x932]=t1;Y[0x932]=t2;}
{r6=(2944)&0xffffff;}
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{int t1=Y[0x937];y0=t1;}
{int t1=Y[0x936];x1=t1;}
{int t1=Y[0x93b];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{r0=(2355)&0xffffff;}
{r1=(2369)&0xffffff;}
{SPILL;f_2b156_8(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x933]=t1;Y[0x933]=t2;}
{b=0;fz=fe=0;fv=0;n5=(128)&0xffffff;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=lim(b);Y[0x93c]=t1;}
{r5=modu(r5,-sx(n5),0x7fff);}
{int t1=sx(r5);Y[0x934]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=X[0x939];r1=(t1)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b121;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2b121:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b127;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b127:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}

{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188012)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{r0=(2816)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188013)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
{x0=6553600;}
{int t1=Y[0x935];a=(i64)(t1)<<32;}
{int t1=X[0x2dead];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=Y[0x938];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x93e];y1=t1;}
{int t1=lim(a);Y[0x938]=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_28537_1(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y1=y1;S.n6=n6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y1=S.y1;n6=S.n6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b142_2(State& S){
i64 a=S.a;int x0=S.x0;int y1=S.y1;u32 n6=S.n6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b142;
L128:;SPILL;return;
L2b142:;{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
{x0=6553600;}
{int t1=Y[0x935];a=(i64)(t1)<<32;}
{int t1=X[0x2dead];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=Y[0x938];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x93e];y1=t1;}
{int t1=lim(a);Y[0x938]=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_28537_1(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b155_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b156_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b17a=0;
{x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=Y[0x93c];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fz=fe=b;fv=0;b=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
if(fz!=0){b=a;}

{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r0=(241920)&0xffffff;}
{int t1=lim(a);X[tox(r2)]=t1;}
{r4=(2368)&0xffffff;}
{n4=(2)&0xffffff;}
{int t1=X[atx(r2)],t2=X[aty(r2)];y1=t1;y0=t2;}
{fc=(u64)b<256;fv=0;b-=256;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=sx(b>>32);n5=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y1=t1;}
{r5=modu(r5,-sx(n5),0x7fff);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{a=((i64)x0<<32);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;}
lc2b17a=127;if(!lc2b17a)goto L2b18a;
L2b17c:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{int t1=x1;u32 t2=r1;int t3=y1;u32 t4=r6;r1=(r1+1)&0xffffff;r6=agu(r6,sx(1),m6);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=y1;u32 t2=r1;r1=(r1-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x1=t1;}
{int t1=x0;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;} E2b17a:if(--lc2b17a>0)goto L2b17c;
L2b18a:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);X[toy(t2)]=t1;}
{int t1=y1;X[toy(r6)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b156_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b17a=0;
{x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=Y[0x93c];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fz=fe=b;fv=0;b=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
if(fz!=0){b=a;}

{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r0=(241920)&0xffffff;}
{int t1=lim(a);X[tox(r2)]=t1;}
{r4=(2368)&0xffffff;}
{n4=(2)&0xffffff;}
{int t1=X[atx(r2)],t2=X[aty(r2)];y1=t1;y0=t2;}
{fc=(u64)b<256;fv=0;b-=256;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=sx(b>>32);n5=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y1=t1;}
{r5=modu(r5,-sx(n5),0x7fff);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{a=((i64)x0<<32);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;}
lc2b17a=127;if(!lc2b17a)goto L2b18a;
L2b17c:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{int t1=x1;u32 t2=r1;int t3=y1;u32 t4=r6;r1=(r1+1)&0xffffff;r6=modu(r6,sx(1),0x7f);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=y1;u32 t2=r1;r1=(r1-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x1=t1;}
{int t1=x0;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;} E2b17a:if(--lc2b17a>0)goto L2b17c;
L2b18a:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);X[toy(t2)]=t1;}
{int t1=y1;X[toy(r6)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b19a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b19a;
L128:;SPILL;return;
L2b191:;{fz=fe=b;fv=0;x0=375;}
if(fz==0)goto L128;
{int t1=x0;Y[0x938]=t1;}
{x0=8323072;}
{int t1=x0;Y[0x93b]=t1;}
SPILL;return;
L2b19a:;
{S.ret=0x2b19c;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{x0=1638400;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=65536;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=X[0x93c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=a;fv=0;X[0x934]=t1;}
if(fz==0)goto L2b191;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;f_2b288_2(S);FILL;}
{int t1=lim(a);a=(i64)(188014)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*256<<9),&a);fz=fe=a;}
{x0=188064;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=x1;a=((i64)x1<<32);X[0x93b]=t1;}
{int t1=x0;fz=fe=a;fv=0;Y[0x93b]=t1;}
{y1=43776;}
{x1=8323072;}
if((fz<0)==fv)goto L2b1cd;
{int t1=lim(a);a=0;fz=fe=0;fv=0;X[0x934]=t1;}

{int t1=lim(a);X[0x93b]=t1;}
{int t1=X[0x2deab];r2=(t1)&0xffffff;}
{SPILL;f_2b491_2(S);FILL;}
{y1=180224;}
{int t1=X[0x2deb1];x1=t1;}
L2b1cd:;{int t1=x1;Y[0x93d]=t1;}
{int t1=X[0x93e];y0=t1;}
{int t1=y1;X[0x93e]=t1;}
{int t1=Y[0x938];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv)){SPILL;f_28527_2(S);FILL;}
{int t1=sx(r1);Y[0x93c]=t1;}
{int t1=Y[0x8e9];y0=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b1d8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);Y[0x93c]=t1;}
{int t1=Y[0x8e9];y0=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b1dd_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x2b1df;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_28e52_2(S);FILL;}
{int t1=lim(a);X[0x93a]=t1;}
{int t1=sx(r1);Y[0x93c]=t1;}
{int t1=Y[0x8e9];y0=t1;}
{a=(i64)(32768)<<32;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b1e7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(32768)<<32;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b1ff_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b1ff;
L128:;SPILL;return;
L2b1ff:;{S.ret=0x2b200;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2ca0b];int t2=lim(a);x0=t1;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x93a];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;X[0x935]=t1;}
if(fz!=0)goto L128;
{int t1=Y[0x93d];x0=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b209_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x93d];x0=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b227_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b227;
L2b21c:;{x0=1677722;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=X[0x936];x0=t1;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);Y[0x937]=t1;}
SPILL;return;
L2b227:;switch(S.over[36]){case 0x0:goto L102b227;case 0x20e700:goto L202b227;default:SPILL;S.trap(0x2b227,S.over[36]);return;}
L2b228:;{S.ret=0x2b229;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=y0;X[0x937]=t1;}
{SPILL;f_2b467_2(S);FILL;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;a=(i64)(2156288)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x937];y0=t1;}
{int t1=lim(a);S.over[36]=t1&0xffffff;X[0x2b227]=t1;}
goto L2b21c;
L102b227:; goto L2b228;
L202b227:;{int t1=y1;y1=t1;} goto L2b228;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b237_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{S.ret=0x2b238;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);Y[0x935]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b23b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b23b;
L29696:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L2b23b:;{S.ret=0x2b23c;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2b44a_2(S);FILL;}
{r1=(2111)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{n1=(282)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
goto L29696;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b246_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b246;
L128:;SPILL;return;
L296b4:;
{a=((i64)y0<<32);x0=393216;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=262144;}
if((fz<0)==fv)goto L296c3;
{b=(i64)(183408)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}

{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L296c3:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-65536;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{x0=169399;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b246:;
{S.ret=0x2b248;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2b454_2(S);FILL;}
{x0=327680;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=65536;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);y0=t1;}
{r1=(2111)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{n1=(282)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
goto L296b4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b257_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{S.ret=0x2b258;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{x0=6291456;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=3145728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz!=0&&(fz<0)==fv))goto L2b269;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{SPILL;f_29afa_1(S);FILL;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[0x941]=t1;}
{int t1=lim(b);Y[0x940]=t1;}
{int t1=lim(a);Y[0x93f]=t1;}
SPILL;return;
L2b269:;{SPILL;f_29afa_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;Y[0x941]=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;Y[0x940]=t1;}

{int t1=lim(b);Y[0x93f]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b276_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b276;
L128:;SPILL;return;
L2b276:;
{S.ret=0x2b278;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{a=(i64)(187595)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187609;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[aty(r2)];x0=t1;}

{int t1=x0;X[0x939]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b284_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);X[0x93c]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b288_2(State& S){
int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b28f=0;
{r1=(2367)&0xffffff;}
{x0=0;}
{r0=(196608)&0xffffff;}
{y0=32768;}
lc2b28f=y0&0xffffff;if(!lc2b28f)goto L2b292;
L2b291:;{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2b28f:if(--lc2b28f>0)goto L2b291;
L2b292:;{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b297(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b29d=0;
{a=0;fz=fe=0;fv=0;r0=(196608)&0xffffff;}
{int t1=sx(r0);Y[0x934]=t1;}
{x0=32768;}
lc2b29d=x0&0xffffff;if(!lc2b29d)goto L2b2a0;
L2b29f:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2b29d:if(--lc2b29d>0)goto L2b29f;
L2b2a0:;{int t1=lim(a);Y[0x938]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r5=r5;S.r6=r6;S.n1=n1;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r5=S.r5;r6=S.r6;n1=S.n1;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b2a3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b2a3;
L128:;SPILL;return;
L2b142:;{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
{x0=6553600;}
{int t1=Y[0x935];a=(i64)(t1)<<32;}
{int t1=X[0x2dead];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=Y[0x938];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x93e];y1=t1;}
{int t1=lim(a);Y[0x938]=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_28537_1(S);FILL;}
SPILL;return;
L2b2a3:;{r2=(2342)&0xffffff;}
{n5=(128)&0xffffff;}
{m5=(32767)&0xffffff;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=Y[0x935];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)-1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=0;}
{int t1=Y[0x937];y0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=Y[0x936];a=(i64)(t1)<<32;}
{r0=(2354)&0xffffff;}
{r1=(2367)&0xffffff;}
{int t1=X[0x2deb2];r6=(t1)&0xffffff;}
{m6=(32767)&0xffffff;}
{SPILL;f_2b2f9_3(S);FILL;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x932]=t1;Y[0x932]=t2;}
{int t1=sx(r6);X[0x2deb2]=t1;}
{m6=(127)&0xffffff;}
{b=0;fz=fe=0;fv=0;n5=(128)&0xffffff;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=lim(b);Y[0x93c]=t1;}
{r5=modu(r5,-sx(n5),0x7fff);}
{int t1=sx(r5);Y[0x934]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{SPILL;f_2b378_1(S);FILL;}
{int t1=X[0x939];r1=(t1)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b2d6;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2b2d6:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b2dc;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b2dc:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}

{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188012)&0xffffff;}
{SPILL;f_2a83c(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{r0=(2944)&0xffffff;}
{r2=(166619)&0xffffff;}
{r3=(188013)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
goto L2b142;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b2f9_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b322=0;int lc2b360=0;
{int t1=X[0x934];b=(i64)(t1)<<32;}
{{u64 q=((i64)-3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2b339;
{x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=Y[0x93c];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fz=fe=b;fv=0;b=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
if(fz!=0){b=a;}

{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r0=(241920)&0xffffff;}
{int t1=lim(a);X[tox(r2)]=t1;}
{r4=(2368)&0xffffff;}
{n4=(2)&0xffffff;}
{int t1=X[atx(r2)],t2=X[aty(r2)];y1=t1;y0=t2;}
{fc=(u64)b<256;fv=0;b-=256;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=sx(b>>32);n5=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y1=t1;}
{r5=modu(r5,-sx(n5),0x7fff);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{a=((i64)x0<<32);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;}
lc2b322=127;if(!lc2b322)goto L2b332;
L2b324:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{int t1=x1;u32 t2=r1;int t3=y1;u32 t4=r6;r1=(r1+1)&0xffffff;r6=modu(r6,-sx(1),0x7fff);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=y1;u32 t2=r1;r1=(r1-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y1=t1;}
{int t1=x0;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;} E2b322:if(--lc2b322>0)goto L2b324;
L2b332:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);X[toy(t2)]=t1;}
{int t1=y1;u32 t2=r6;r6=modu(r6,-sx(1),0x7fff);X[toy(t2)]=t1;}
SPILL;return;
L2b339:;{x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=Y[0x93c];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fz=fe=b;fv=0;b=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
if(fz!=0){b=a;}

{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r0=(241920)&0xffffff;}
{int t1=lim(a);X[tox(r2)]=t1;}
{r4=(2368)&0xffffff;}
{n4=(2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;y1=t2;y0=t3;}
{fc=(u64)b<256;fv=0;b-=256;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=Y[0x934];r5=(t1)&0xffffff;}
{int t1=sx(b>>32);n5=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y1=t1;}
{r5=modu(r5,-sx(n5),0x7fff);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{a=((i64)x0<<32);}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;}
lc2b360=127;if(!lc2b360)goto L2b372;
L2b362:;
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);x0=t2;}
{int t1=sx(b>>8);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,-sx(1),0x7fff);a=((i64)x0<<32);X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-n4)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=sx(b>>32);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n5=(t1)&0xffffff;} E2b360:if(--lc2b360>0)goto L2b362;
L2b372:;{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}

{int t1=lim(a);u32 t2=r5;r5=modu(r5,-sx(n5),0x7fff);X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,-sx(1),0x7fff);X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b378_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b445=0;int lc2b3a8=0;int lc2b3b4=0;int lc2b3c9=0;
{int t1=X[0x2dead];a=(i64)(t1)<<32;}
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);y1=t1;}
{int t1=X[0x2deaf];y0=t1;}
{x0=-8388608;}
{int t1=y1;b=((i64)y0<<32);X[0x2dea2]=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=3355443;}
{a=((i64)y1*y0<<9);fv=0;fz=fe=a;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=6291456;}
{int t1=lim(a);a=((i64)x0<<32);X[0x2dea4]=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=5200937;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2dea5]=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{x0=3774874;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2dea7]=t1;}
{a=(i64)(2097152)<<32;}
{x1=4613734;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{x0=4026532;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{x0=2516582;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2dea8]=t1;}
{r1=(2944)&0xffffff;}
{int t1=X[0x2deab];r2=(t1)&0xffffff;}
{r0=(2816)&0xffffff;}
lc2b3a8=44;if(!lc2b3a8)goto L2b3ac;
L2b3aa:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2b3a8:if(--lc2b3a8>0)goto L2b3aa;
L2b3ac:;{r0=(2816)&0xffffff;}
{m0=(37)&0xffffff;}
{r2=(188066)&0xffffff;}
{r6=(2816)&0xffffff;}
{m6=(8)&0xffffff;}
lc2b3b4=9;if(!lc2b3b4)goto L2b3b8;
L2b3b6:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r6;r6=modu(r6,sx(1),0x8);X[toy(t2)]=t1;} E2b3b4:if(--lc2b3b4>0)goto L2b3b6;
L2b3b8:;{m2=(32767)&0xffffff;}
{int t1=X[0x2deb3];r3=(t1)&0xffffff;}
{int t1=sx(m2);m3=(t1)&0xffffff;}
{int t1=X[0x2deb4];r4=(t1)&0xffffff;}
{int t1=sx(m2);m4=(t1)&0xffffff;}
{int t1=X[0x2deb5];r5=(t1)&0xffffff;}
{int t1=sx(m2);m5=(t1)&0xffffff;}
{int t1=X[0x2deb6];r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n2=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n3=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n4=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n5=(t2)&0xffffff;}
lc2b3c9=128;if(!lc2b3c9)goto L2b432;
L2b3cb:;{int t1=X[atx(r3)];u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x8);x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x8);b=((i64)y1*y0<<9);fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r3;r3=modu(r3,sx(n3),0x7fff);a=((i64)x1*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=modu(r4,sx(n4),0x7fff);b=((i64)x1*y0<<9);fv=0;fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n3=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n4=(t2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r2=modu(r2,sx(n2),0x7fff);r5=modu(r5,sx(n5),0x7fff);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;n5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;n2=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r3=modu(r3,sx(n3),0x7fff);r4=modu(r4,sx(n4),0x7fff);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;n3=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;n4=(t2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r2=modu(r2,sx(n2),0x7fff);r5=modu(r5,sx(n5),0x7fff);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;n5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;n2=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r3=modu(r3,sx(n3),0x7fff);r4=modu(r4,sx(n4),0x7fff);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;n3=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;n4=(t2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r2=modu(r2,sx(n2),0x7fff);r5=modu(r5,sx(n5),0x7fff);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;n5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;n2=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r3=modu(r3,sx(n3),0x7fff);r4=modu(r4,sx(n4),0x7fff);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;n3=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;n4=(t2)&0xffffff;}
{int t1=lim(a);X[tox(r1)]=t1;}
{int t1=X[atx(r2)];u32 t2=r5;int t3=X[aty(t2)];r5=modu(r5,sx(n5),0x7fff);x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);a=((i64)x1<<32);n5=(t2)&0xffffff;}
{int t1=X[atx(r3)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)x1<<32);X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r2;u32 t3=r6;int t4=X[aty(t3)];r2=modu(r2,sx(n2),0x7fff);r6=modu(r6,sx(1),0x8);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n2=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r3;u32 t3=r6;int t4=X[aty(t3)];r3=modu(r3,sx(n3),0x7fff);r6=modu(r6,sx(1),0x8);X[tox(t2)]=t1;y1=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x7fff);x1=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x7fff);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;n3=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x7fff);x1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r2=modu(r2,sx(n2),0x7fff);r4=modu(r4,sx(n4),0x7fff);b=(i64)(t2)<<32;X[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,-sx(1),0x7fff);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;n4=(t2)&0xffffff;}
{int t1=X[atx(r3)];u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x8);x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(n4),0x7fff);b=((i64)x1<<32);x1=t1;a=(i64)(t3)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;n2=(t2)&0xffffff;}

{int t1=lim(b);u32 t2=r3;r3=modu(r3,sx(n3),0x7fff);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n3=(t2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=modu(r2,sx(n2),0x7fff);a=((i64)x1<<32);b=(i64)(t2)<<32;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;n4=(t2)&0xffffff;}

{int t1=lim(a);u32 t2=r5;r5=modu(r5,sx(n5),0x7fff);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n5=(t2)&0xffffff;}
{int t1=lim(b);int t2=X[aty(r4)];b=((i64)y1<<32);x1=t1;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;n2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x8);y0=t2;}
{int t1=lim(b);u32 t2=r3;r3=modu(r3,sx(n3),0x7fff);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n3=(t2)&0xffffff;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,sx(n4),0x7fff);a=((i64)x1<<32);x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;n4=(t2)&0xffffff;}
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r5;r5=modu(r5,sx(n5),0x7fff);x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;n5=(t2)&0xffffff;}
{int t1=X[aty(r4)];a=(i64)(t1)<<32;}
{int t1=lim(b);u32 t2=r2;int t3=lim(b);r2=modu(r2,sx(n2),0x7fff);b=((i64)x1<<32);X[tox(t2)]=t1;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;n2=(t2)&0xffffff;}
{int t1=X[aty(r5)];x1=t1;}
{int t1=lim(b);u32 t2=r3;r3=modu(r3,sx(n3),0x7fff);fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n3=(t2)&0xffffff;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,sx(n4),0x7fff);a=((i64)x1<<32);x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;n4=(t2)&0xffffff;}
{int t1=X[atx(r2)];u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x8);b=(i64)(t1)<<32;y0=t3;}
{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r5;r5=modu(r5,sx(n5),0x7fff);x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;n5=(t2)&0xffffff;}
{int t1=X[atx(r0)];u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x8);x0=t1;a=(i64)(t3)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r2;int t3=lim(b);r2=modu(r2,sx(n2),0x7fff);b=((i64)x1<<32);X[tox(t2)]=t1;y1=t3;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x25);fv=a==INT64_MIN;a=mag(a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=X[aty(r5)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x1=t1;}
{int t1=lim(a);int t2=X[aty(r4)];x0=t1;a=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r3;u32 t3=r6;int t4=X[aty(t3)];r3=modu(r3,sx(n3),0x7fff);r6=modu(r6,sx(1),0x8);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[tox(t2)]=t1;y1=t4;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,sx(n4),0x7fff);a=((i64)x1<<32);x1=t1;X[toy(t3)]=t2;}
{int t1=sx(b>>32);fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t1;}
{int t1=y0;n4=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,sx(n5),0x7fff);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[toy(t2)]=t1;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;n5=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{r4=modu(r4,-sx(n4),0x7fff);}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x7fff);a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(n4),0x7fff);y0=t2;}
{r5=modu(r5,-sx(n5),0x7fff);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=modu(r5,sx(1),0x7fff);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r5;int t3=X[aty(t2)];r5=modu(r5,sx(n5),0x7fff);a=((i64)y0<<32);x1=t1;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;n5=(t2)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n2=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;n3=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,sx(n4),0x7fff);X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n4=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=modu(r5,sx(n5),0x7fff);X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x25);n5=(t2)&0xffffff;} E2b3c9:if(--lc2b3c9>0)goto L2b3cb;
L2b432:;{int t1=sx(r3);X[0x2deb3]=t1;}
{int t1=sx(r4);X[0x2deb4]=t1;}
{int t1=sx(r5);X[0x2deb5]=t1;}
{int t1=sx(r2);X[0x2deb6]=t1;}
{m0=(16777215)&0xffffff;}
{int t1=sx(m0);m1=(t1)&0xffffff;}
{int t1=sx(m0);m2=(t1)&0xffffff;}
{int t1=sx(m0);m3=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
{int t1=sx(m0);m5=(t1)&0xffffff;}
{int t1=X[0x2deab];r2=(t1)&0xffffff;}
{r0=(2816)&0xffffff;}
lc2b445=44;if(!lc2b445)goto L2b449;
L2b447:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E2b445:if(--lc2b445>0)goto L2b447;
L2b449:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b44a_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);X[0x2deae]=t1;}
{SPILL;f_144_1(S);FILL;}
{int t1=X[0x2deac];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);X[0x2dead]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b454_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);X[0x2deb0]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{SPILL;f_153_2(S);FILL;}
{int t1=X[0x2deac];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{x0=8257536;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=131072;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2deaf]=t1;}
{int t1=X[0x2deb0];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b467_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b467;
L128:;SPILL;return;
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
L2b467:;
{set1(a,(int)(a>>32)&(-65536));fz=sx(a>>32);fv=0;}
{{i64 s=a;int n=15;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{x0=188087;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=188093;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r5=(t1)&0xffffff;}



{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];x0=t1;}
{int t1=sx(r2);X[0x2deab]=t1;}
{int t1=x0;X[0x2deac]=t1;}
{SPILL;f_2b491_2(S);FILL;}
{int t1=X[0x934];b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;x1=t1;}
if((fz<0)==fv)goto L128;
{int t1=X[0x2deab];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;f_2b288_2(S);FILL;}
{int t1=X[0x2deb1];x0=t1;}
{int t1=x0;Y[0x93d]=t1;}
{int t1=sx(r1);Y[0x93c]=t1;}
{int t1=Y[0x8e9];y0=t1;}
goto L2b1e7;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b487_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b487;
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
L2b487:;{int t1=X[0x2deb1];x0=t1;}
{int t1=x0;Y[0x93d]=t1;}
{int t1=sx(r1);Y[0x93c]=t1;}
{int t1=Y[0x8e9];y0=t1;}
goto L2b1e7;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b491_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b491;
L2b454:;{int t1=lim(a);X[0x2deb0]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{SPILL;f_153_2(S);FILL;}
{int t1=X[0x2deac];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{x0=8257536;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=131072;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2deaf]=t1;}
{int t1=X[0x2deb0];a=(i64)(t1)<<32;}
SPILL;return;
L2b491:;{u32 t1=r2;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=((i64)x0<<32);}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{int t1=lim(b);X[0x2deb1]=t1;}
{int t1=Y[0x934];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=229376;}
{int t1=lim(a);x0=32768;y1=t1;}
{a=((i64)y1<<32);}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2deb2]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2deb3]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2deb4]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2deb5]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2deb6]=t1;}
{int t1=X[0x2deae];a=(i64)(t1)<<32;}
{SPILL;f_2b44a_2(S);FILL;}
{int t1=X[0x2deb0];a=(i64)(t1)<<32;}
goto L2b454;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b4c5_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b4dc=0;int lc2b4ee=0;int lc2b52d=0;int lc2b5d8=0;int lc2b604=0;int lc2b6b2=0;int lc2b6c0=0;int lc2b6ca=0;
goto L2b4c5;
L128:;SPILL;return;
L2b4c5:;{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x3c04a];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2b4da;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2b4e4;
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b4f6;
{{u64 q=((i64)262144<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2b50b;
L2b4da:;{r6=(2944)&0xffffff;}
lc2b4dc=128;if(!lc2b4dc)goto L2b4e3;
L2b4de:;{int t1=X[atx(r6)],t2=X[aty(r6)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{u32 t1=r6;int t2=lim(a),t3=lim(b);r6=modu(r6,sx(1),0x7f);X[tox(t1)]=t2;X[toy(t1)]=t3;} E2b4dc:if(--lc2b4dc>0)goto L2b4de;
L2b4e3:;SPILL;return;
L2b4e4:;{r6=(2944)&0xffffff;}
{r2=(2816)&0xffffff;}
{x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);y0=t1;}
lc2b4ee=128;if(!lc2b4ee)goto L2b4f5;
L2b4f0:;{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=modu(r6,sx(1),0x7f);x1=t2;x0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2b4ee:if(--lc2b4ee>0)goto L2b4f0;
L2b4f5:;goto L2b536;
L2b4f6:;{a=0;fz=fe=0;fv=0;r2=(2816)&0xffffff;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;}}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r6=(2816)&0xffffff;}
{r2=(242048)&0xffffff;}
{SPILL;f_29378_1(S);FILL;}
goto L2b536;
L2b50b:;{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x3c049];r2=(t1)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b51d;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L2b51d:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b523;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b523:;{n2=(128)&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}



{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r2;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r6=(2816)&0xffffff;}
{int t1=lim(a);y1=t1;}
lc2b52d=128;if(!lc2b52d)goto L2b535;
L2b52f:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} E2b52d:if(--lc2b52d>0)goto L2b52f;
L2b535:;goto L2b536;
L2b536:;{SPILL;f_2b750_1(S);FILL;}
{x0=0;}
{int t1=x0;X[0x3c048]=t1;}
{r0=(245500)&0xffffff;}
{int t1=sx(r0);X[0x3c03e]=t1;}
{int t1=X[0x3c03d];b=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz==0||(fz<0)!=fv)){b=((i64)x0<<32);}

{int t1=lim(b);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xb];x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);fv=b==INT64_MIN;b=mag(b);fz=fe=b;y1=t1;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;X[0x3c03f]=t1;}
fc=0;
{int t1=lim(b);set0(a,t1);}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(x1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)x1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)y1<<32);}
{int t1=sx(a>>8);a=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);int t2=lim(a);X[0x3c040]=t1;y1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_149_1(S);FILL;}
{int t1=y1;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0x3c03f];fz=fe=b;fv=0;x0=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=y1;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}

{int t1=lim(a);X[0x3c03f]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xa];x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{x0=4194304;}
{int t1=lim(a);y1=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x3c03c];b=(i64)(t1)<<32;}
{{i64 s=b;int n=14;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c041]=t1;}
{b=a;a=(i64)(2097152)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*2097152<<9),&a);fz=fe=a;}
{x0=6815744;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c042]=t1;}
{int t1=X[0x3c03d];b=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz==0||(fz<0)!=fv)){b=((i64)x0<<32);}

{int t1=lim(b);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xb];x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);a=0;fz=fe=0;fv=0;X[0x3c043]=t1;}
fc=0;
{int t1=lim(b);set0(a,t1);}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(x1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)x1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>8);a=(i64)(t1)<<32;}

{int t1=lim(a);X[0x3c044]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xa];x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{x0=4194304;}
{int t1=lim(a);y1=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x3c03c];b=(i64)(t1)<<32;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c045]=t1;}
{b=a;a=(i64)(2097152)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*2097152<<9),&a);fz=fe=a;}
{x0=6815744;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c046]=t1;}
{a=0;fz=fe=0;fv=0;r2=(2944)&0xffffff;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;}}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b5c9;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L2b5c9:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b5cf;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b5cf:;{n2=(128)&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}



{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r2;}
{b=0;fz=fe=0;fv=0;r6=(2816)&0xffffff;}
lc2b5d8=128;if(!lc2b5d8)goto L2b5e0;
L2b5da:;{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);fv=a==INT64_MIN;a=mag(a);fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2b5d8:if(--lc2b5d8>0)goto L2b5da;
L2b5e0:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x3c04b];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{x0=524288;}
{y0=3750;}
{int t1=lim(a);X[0x3c04b]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2b5fd;
if((fz<0)!=fv)goto L2b5f1;
if(fz==0){SPILL;f_2b7a8_1(S);FILL;}
goto L2b5f3;
L2b5f1:;{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b5f8;
L2b5f3:;{a=0;fz=fe=0;fv=0;r6=(2944)&0xffffff;}
for(int q=128;q>0;q--){{u32 t1=r6;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r6=modu(r6,sx(1),0x7f);X[tox(t1)]=t2;X[toy(t1)]=t3;}}
SPILL;return;
L2b5f8:;{int t1=y0;X[0x3c04b]=t1;}
{SPILL;f_2b7a8_1(S);FILL;}
goto L2b602;
L2b5fd:;{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y0<<32);}

{int t1=lim(a);X[0x3c04b]=t1;}
L2b602:;{int t1=X[0x3c03c];x0=t1;}
lc2b604=x0&0xffffff;if(!lc2b604)goto L2b6a4;
L2b606:;{int t1=X[0x3c03e];r0=(t1)&0xffffff;}
{int t1=X[0x3c03f];b=(i64)(t1)<<32;}
{int t1=X[0x3c041];y0=t1;}
{int t1=X[0x3c042];a=(i64)(t1)<<32;}
{r6=(2816)&0xffffff;}
{r4=(177912)&0xffffff;}
{fz=fe=b;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2b68e;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b68e;
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{fz=fe=b;fv=0;y1=6400;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);x0=t1;b=(i64)(1536)<<32;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;}
{S.ret=0x2b620;SPILL;f_2b6cf_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3c048];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c048]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x3c03e];r0=(t1)&0xffffff;}
{n0=(8)&0xffffff;}
{int t1=X[0x3c043];a=(i64)(t1)<<32;}
{x0=2359296;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x53)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{x0=1572864;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=44;}
{int t1=lim(a);y0=t1;}
{a=(i64)(183438)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{int t1=X[0xd];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r0=(r0+n0)&0xffffff;}
{int t1=X[atx(r0)];b=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}

{int t1=lim(b);X[tox(r0)]=t1;}
{int t1=X[0x2cac1];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x32)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x31)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=a;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=X[atx(r0)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{int t1=X[aty(r0)];b=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y0<<32);}
{int t1=X[aty(r0)];y1=t1;}
{int t1=lim(b);X[toy(r0)]=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=7;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=y1;X[0xd]=t1;}
{int t1=lim(b);Y[0xd]=t1;}
{int t1=X[0x3c03e];r0=(t1)&0xffffff;}
{n0=(4)&0xffffff;}
{int t1=X[0x3c043];b=(i64)(t1)<<32;}
{int t1=X[0x3c045];y0=t1;}
{int t1=X[0x3c046];a=(i64)(t1)<<32;}
{r6=(2816)&0xffffff;}
{r2=(2944)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{r4=(177955)&0xffffff;}
{fz=fe=b;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2b68e;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b68e;
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{fz=fe=b;fv=0;y1=6400;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);x0=t1;b=(i64)(1536)<<32;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=768;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{S.ret=0x2b688;SPILL;f_2b6cf_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3c048];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c048]=t1;}
L2b68e:;{int t1=X[0x3c03e];a=(i64)(t1)<<32;}
{{u64 q=((i64)10<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c03e]=t1;}
{int t1=X[0x3c03f];a=(i64)(t1)<<32;}
{int t1=X[0x3c040];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c03f]=t1;}
{int t1=X[0x3c043];a=(i64)(t1)<<32;}
{int t1=X[0x3c044];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c043]=t1;} E2b604:if(--lc2b604>0)goto L2b606;
L2b6a4:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{r2=(2816)&0xffffff;}
{r6=(2944)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x24)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(8388607)<<32;}
if(fz==0)goto L2b6c8;
if((fz<0)!=fv)goto L2b6bb;
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);y1=t1;}
{int t1=lim(a);x1=t1;}
lc2b6b2=128;if(!lc2b6b2)goto L2b6ba;
L2b6b4:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} E2b6b2:if(--lc2b6b2>0)goto L2b6b4;
L2b6ba:;goto L2b6c8;
L2b6bb:;{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);y1=t1;}
{int t1=lim(a);x1=t1;}
lc2b6c0=128;if(!lc2b6c0)goto L2b6c8;
L2b6c2:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} E2b6c0:if(--lc2b6c0>0)goto L2b6c2;
L2b6c8:;{r6=(2944)&0xffffff;}
lc2b6ca=128;if(!lc2b6ca)goto L2b6ce;
L2b6cc:;{int t1=X[aty(r6)];x0=t1;}
{int t1=x0;u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;} E2b6ca:if(--lc2b6ca>0)goto L2b6cc;
L2b6ce:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b4c5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b4dc=0;int lc2b4ee=0;int lc2b52d=0;int lc2b5d8=0;int lc2b604=0;int lc2b6b2=0;int lc2b6c0=0;int lc2b6ca=0;
goto L2b4c5;
L128:;SPILL;return;
L2b4c5:;{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x3c04a];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2b4da;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2b4e4;
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b4f6;
{{u64 q=((i64)262144<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2b50b;
L2b4da:;{r6=(2944)&0xffffff;}
lc2b4dc=128;if(!lc2b4dc)goto L2b4e3;
L2b4de:;{int t1=X[atx(r6)],t2=X[aty(r6)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{u32 t1=r6;int t2=lim(a),t3=lim(b);r6=agu(r6,sx(1),m6);X[tox(t1)]=t2;X[toy(t1)]=t3;} E2b4dc:if(--lc2b4dc>0)goto L2b4de;
L2b4e3:;SPILL;return;
L2b4e4:;{r6=(2944)&0xffffff;}
{r2=(2816)&0xffffff;}
{x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);y0=t1;}
lc2b4ee=128;if(!lc2b4ee)goto L2b4f5;
L2b4f0:;{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=agu(r6,sx(1),m6);x1=t2;x0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2b4ee:if(--lc2b4ee>0)goto L2b4f0;
L2b4f5:;goto L2b536;
L2b4f6:;{a=0;fz=fe=0;fv=0;r2=(2816)&0xffffff;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;}}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r6=(2816)&0xffffff;}
{r2=(242048)&0xffffff;}
{SPILL;f_29378_2(S);FILL;}
goto L2b536;
L2b50b:;{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x3c049];r2=(t1)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b51d;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L2b51d:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b523;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b523:;{n2=(128)&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}



{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r2;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r6=(2816)&0xffffff;}
{int t1=lim(a);y1=t1;}
lc2b52d=128;if(!lc2b52d)goto L2b535;
L2b52f:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2b52d:if(--lc2b52d>0)goto L2b52f;
L2b535:;goto L2b536;
L2b536:;{SPILL;f_2b750_2(S);FILL;}
{x0=0;}
{int t1=x0;X[0x3c048]=t1;}
{r0=(245500)&0xffffff;}
{int t1=sx(r0);X[0x3c03e]=t1;}
{int t1=X[0x3c03d];b=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz==0||(fz<0)!=fv)){b=((i64)x0<<32);}

{int t1=lim(b);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xb];x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);fv=b==INT64_MIN;b=mag(b);fz=fe=b;y1=t1;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;X[0x3c03f]=t1;}
fc=0;
{int t1=lim(b);set0(a,t1);}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(x1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)x1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)y1<<32);}
{int t1=sx(a>>8);a=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);int t2=lim(a);X[0x3c040]=t1;y1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_149_1(S);FILL;}
{int t1=y1;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0x3c03f];fz=fe=b;fv=0;x0=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=y1;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}

{int t1=lim(a);X[0x3c03f]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xa];x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{x0=4194304;}
{int t1=lim(a);y1=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x3c03c];b=(i64)(t1)<<32;}
{{i64 s=b;int n=14;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c041]=t1;}
{b=a;a=(i64)(2097152)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*2097152<<9),&a);fz=fe=a;}
{x0=6815744;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c042]=t1;}
{int t1=X[0x3c03d];b=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz==0||(fz<0)!=fv)){b=((i64)x0<<32);}

{int t1=lim(b);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xb];x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);a=0;fz=fe=0;fv=0;X[0x3c043]=t1;}
fc=0;
{int t1=lim(b);set0(a,t1);}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(x1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)x1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>8);a=(i64)(t1)<<32;}

{int t1=lim(a);X[0x3c044]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0xa];x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{x0=4194304;}
{int t1=lim(a);y1=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x3c03c];b=(i64)(t1)<<32;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c045]=t1;}
{b=a;a=(i64)(2097152)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*2097152<<9),&a);fz=fe=a;}
{x0=6815744;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c046]=t1;}
{a=0;fz=fe=0;fv=0;r2=(2944)&0xffffff;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;}}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2b5c9;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L2b5c9:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2b5cf;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2b5cf:;{n2=(128)&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}



{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r2;}
{b=0;fz=fe=0;fv=0;r6=(2816)&0xffffff;}
lc2b5d8=128;if(!lc2b5d8)goto L2b5e0;
L2b5da:;{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);fv=a==INT64_MIN;a=mag(a);fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2b5d8:if(--lc2b5d8>0)goto L2b5da;
L2b5e0:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x3c04b];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{x0=524288;}
{y0=3750;}
{int t1=lim(a);X[0x3c04b]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2b5fd;
if((fz<0)!=fv)goto L2b5f1;
if(fz==0){SPILL;f_2b7a8_2(S);FILL;}
goto L2b5f3;
L2b5f1:;{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b5f8;
L2b5f3:;{a=0;fz=fe=0;fv=0;r6=(2944)&0xffffff;}
for(int q=128;q>0;q--){{u32 t1=r6;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r6=agu(r6,sx(1),m6);X[tox(t1)]=t2;X[toy(t1)]=t3;}}
SPILL;return;
L2b5f8:;{int t1=y0;X[0x3c04b]=t1;}
{SPILL;f_2b7a8_2(S);FILL;}
goto L2b602;
L2b5fd:;{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y0<<32);}

{int t1=lim(a);X[0x3c04b]=t1;}
L2b602:;{int t1=X[0x3c03c];x0=t1;}
lc2b604=x0&0xffffff;if(!lc2b604)goto L2b6a4;
L2b606:;{int t1=X[0x3c03e];r0=(t1)&0xffffff;}
{int t1=X[0x3c03f];b=(i64)(t1)<<32;}
{int t1=X[0x3c041];y0=t1;}
{int t1=X[0x3c042];a=(i64)(t1)<<32;}
{r6=(2816)&0xffffff;}
{r4=(177912)&0xffffff;}
{fz=fe=b;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2b68e;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b68e;
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{fz=fe=b;fv=0;y1=6400;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);x0=t1;b=(i64)(1536)<<32;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;}
{S.ret=0x2b620;SPILL;f_2b6cf_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3c048];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c048]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x3c03e];r0=(t1)&0xffffff;}
{n0=(8)&0xffffff;}
{int t1=X[0x3c043];a=(i64)(t1)<<32;}
{x0=2359296;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x53)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{x0=1572864;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=44;}
{int t1=lim(a);y0=t1;}
{a=(i64)(183438)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{int t1=X[0xd];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r0=(r0+n0)&0xffffff;}
{int t1=X[atx(r0)];b=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}

{int t1=lim(b);X[tox(r0)]=t1;}
{int t1=X[0x2cac1];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x32)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x31)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=a;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=X[atx(r0)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{int t1=X[aty(r0)];b=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y0<<32);}
{int t1=X[aty(r0)];y1=t1;}
{int t1=lim(b);X[toy(r0)]=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=7;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=y1;X[0xd]=t1;}
{int t1=lim(b);Y[0xd]=t1;}
{int t1=X[0x3c03e];r0=(t1)&0xffffff;}
{n0=(4)&0xffffff;}
{int t1=X[0x3c043];b=(i64)(t1)<<32;}
{int t1=X[0x3c045];y0=t1;}
{int t1=X[0x3c046];a=(i64)(t1)<<32;}
{r6=(2816)&0xffffff;}
{r2=(2944)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{r4=(177955)&0xffffff;}
{fz=fe=b;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2b68e;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b68e;
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{fz=fe=b;fv=0;y1=6400;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);x0=t1;b=(i64)(1536)<<32;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=768;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{S.ret=0x2b688;SPILL;f_2b6cf_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3c048];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c048]=t1;}
L2b68e:;{int t1=X[0x3c03e];a=(i64)(t1)<<32;}
{{u64 q=((i64)10<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c03e]=t1;}
{int t1=X[0x3c03f];a=(i64)(t1)<<32;}
{int t1=X[0x3c040];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c03f]=t1;}
{int t1=X[0x3c043];a=(i64)(t1)<<32;}
{int t1=X[0x3c044];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x3c043]=t1;} E2b604:if(--lc2b604>0)goto L2b606;
L2b6a4:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{r2=(2816)&0xffffff;}
{r6=(2944)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x24)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(8388607)<<32;}
if(fz==0)goto L2b6c8;
if((fz<0)!=fv)goto L2b6bb;
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);y1=t1;}
{int t1=lim(a);x1=t1;}
lc2b6b2=128;if(!lc2b6b2)goto L2b6ba;
L2b6b4:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2b6b2:if(--lc2b6b2>0)goto L2b6b4;
L2b6ba:;goto L2b6c8;
L2b6bb:;{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);y1=t1;}
{int t1=lim(a);x1=t1;}
lc2b6c0=128;if(!lc2b6c0)goto L2b6c8;
L2b6c2:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2b6c0:if(--lc2b6c0>0)goto L2b6c2;
L2b6c8:;{r6=(2944)&0xffffff;}
lc2b6ca=128;if(!lc2b6ca)goto L2b6ce;
L2b6cc:;{int t1=X[aty(r6)];x0=t1;}
{int t1=x0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E2b6ca:if(--lc2b6ca>0)goto L2b6cc;
L2b6ce:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.r5=r5;S.n5=n5;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;r5=S.r5;n5=S.n5;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b6cf_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);X[0x2daf6]=t1;}
{int t1=lim(b);x0=2048;y1=t1;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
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
SPILL;S.call(r4,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.r5=r5;S.n5=n5;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;r5=S.r5;n5=S.n5;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b6cf_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);X[0x2daf6]=t1;}
{int t1=lim(b);x0=2048;y1=t1;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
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
SPILL;S.call(r4,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.r5=r5;S.r6=r6;S.n6=n6;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;r5=S.r5;r6=S.r6;n6=S.n6;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b6f8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b70b=0;int lc2b71e=0;int lc2b6fd=0;
{SPILL;f_3ba26_2(S);FILL;}
{int t1=sx(r0);Y[0xe]=t1;}
{r5=(16)&0xffffff;}
{int t1=sx(r5);r4=(t1)&0xffffff;}
lc2b6fd=4;if(!lc2b6fd)goto L2b701;
L2b6ff:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2b6fd:if(--lc2b6fd>0)goto L2b6ff;
L2b701:;{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}r5=((int)t1)&0xffffff;}
{n6=(2)&0xffffff;}
{r0=(2320)&0xffffff;}
{m0=(4)&0xffffff;}
{m4=(1)&0xffffff;}
{m5=(1)&0xffffff;}
;
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(n6),m6);b=0;fz=fe=0;fv=0;y1=t2;}
lc2b70b=64;if(!lc2b70b)goto L2b715;
L2b70d:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=modu(r4,sx(1),0x1);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=modu(r5,sx(1),0x1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;X[toy(r4)]=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(n6),m6);y1=t2;}
{int t1=lim(up(a));fv=a==INT64_MIN;a=mag(a);fz=fe=a;X[toy(r5)]=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2b70b:if(--lc2b70b>0)goto L2b70d;
L2b715:;{{i64 s=b;int n=6;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=lim(up(b));X[0xd]=t1;}
{int t1=Y[0xe];r0=(t1)&0xffffff;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{r5=(16)&0xffffff;}
lc2b71e=4;if(!lc2b71e)goto L2b722;
L2b720:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2b71e:if(--lc2b71e>0)goto L2b720;
L2b722:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b723_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b72a=0;int lc2b737=0;int lc2b74b=0;
{SPILL;f_3ba26_2(S);FILL;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=Y[0xd];x1=t1;}
{int t1=sx(r0);Y[0xe]=t1;}
{r5=(16)&0xffffff;}
{int t1=sx(r5);r4=(t1)&0xffffff;}
lc2b72a=4;if(!lc2b72a)goto L2b72e;
L2b72c:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2b72a:if(--lc2b72a>0)goto L2b72c;
L2b72e:;{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}r5=((int)t1)&0xffffff;}
{r0=(2320)&0xffffff;}
{m0=(4)&0xffffff;}
{m4=(1)&0xffffff;}
{m5=(1)&0xffffff;}
;
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);y1=t2;}
lc2b737=128;if(!lc2b737)goto L2b744;
L2b739:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=modu(r4,sx(1),0x1);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=modu(r5,sx(1),0x1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[toy(r4)]=t1;}
{int t1=lim(up(b));int t2=X[aty(r2)];{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;y0=t2;}
{int t1=lim(up(a));a=((i64)y0<<32);y0=t1;}
{int t1=y0;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[toy(r5)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);y1=t2;}
{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2b737:if(--lc2b737>0)goto L2b739;
L2b744:;{int t1=Y[0xe];r0=(t1)&0xffffff;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{r6=agu(r6,-sx(1),m6);}
;
{r5=(16)&0xffffff;}
lc2b74b=4;if(!lc2b74b)goto L2b74f;
L2b74d:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2b74b:if(--lc2b74b>0)goto L2b74d;
L2b74f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b750_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b766=0;int lc2b76c=0;
goto L2b750;
L128:;SPILL;return;
L2b750:;{u32 t1=r4;{u32&r=t1;r=(r+0x53)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=32;}
{int t1=X[0x3c03d];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);X[0x3c03c]=t1;}
{int t1=lim(b);X[0x3c03d]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{r0=(245500)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=0;}
{fz=fe=b;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2b76a;
lc2b766=lim(b)&0xffffff;if(!lc2b766)goto L2b76a;
L2b768:;for(int q=10;q>0;q--){{r0=(r0+1)&0xffffff;}} E2b766:if(--lc2b766>0)goto L2b768;
L2b76a:;{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2b770;
lc2b76c=lim(a)&0xffffff;if(!lc2b76c)goto L2b770;
L2b76e:;for(int q=10;q>0;q--){{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}} E2b76c:if(--lc2b76c>0)goto L2b76e;
L2b770:;{SPILL;f_2b7a8_1(S);FILL;}
{int t1=X[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b750_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2b766=0;int lc2b76c=0;
goto L2b750;
L128:;SPILL;return;
L2b750:;{u32 t1=r4;{u32&r=t1;r=(r+0x53)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=32;}
{int t1=X[0x3c03d];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);X[0x3c03c]=t1;}
{int t1=lim(b);X[0x3c03d]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{r0=(245500)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=0;}
{fz=fe=b;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2b76a;
lc2b766=lim(b)&0xffffff;if(!lc2b766)goto L2b76a;
L2b768:;for(int q=10;q>0;q--){{r0=(r0+1)&0xffffff;}} E2b766:if(--lc2b766>0)goto L2b768;
L2b76a:;{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2b770;
lc2b76c=lim(a)&0xffffff;if(!lc2b76c)goto L2b770;
L2b76e:;for(int q=10;q>0;q--){{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}} E2b76c:if(--lc2b76c>0)goto L2b76e;
L2b770:;{SPILL;f_2b7a8_2(S);FILL;}
{int t1=X[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b774_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc2aeb2=0;int lc28594=0;int lc2b7a0=0;
goto L2b774;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7a8_1(State& S){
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
}
