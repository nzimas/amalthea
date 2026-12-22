// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's synthesis program, partly translated from an instrument's DSP code. Written by a tool, never edited by hand.
#include "vault_biofield_core.hpp"
namespace biofield {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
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
if(fz!=0){SPILL;S.call(r1,11);return;}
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
void f_305_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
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
if(fz!=0){SPILL;S.call(r1,12);return;}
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
void f_305_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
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
if(fz!=0){SPILL;S.call(r1,13);return;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=modu(r4,sx(1),0x17);r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x8),0x17);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0x1f);r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0x1f);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0x1f);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0xf);r3=wrap(r3,(int)n3,0x7);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0xf);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=modu(r4,sx(1),0x17);r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x8),0x17);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0xf);r3=wrap(r3,(int)n3,0x7);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0xf);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_334_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=672;}
goto L339;
L339:;{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0x1f);r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0x1f);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0x1f);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=modu(r4,sx(1),0x17);r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x8),0x17);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0x1f);r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0x1f);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0x1f);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0xf);r3=wrap(r3,(int)n3,0x7);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0xf);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=modu(r4,sx(1),0x17);r3=wrap(r3,(int)n3,0xf);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x8),0x17);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0xf);r3=wrap(r3,(int)n3,0x7);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0xf);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_337_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=710;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=713;}
{x1=8380219;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r3;r4=wrap(r4,1,0x1f);r3=modu(r3,sx(n3),0x17);b=((i64)x0<<32);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x8,0x1f);}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r4;r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);a=(i64)(t2)<<32;y0=t4;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0xb];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0x1f);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
for(int q=8;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_34e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=820;}
goto L353;
L353:;{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_34e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=820;}
goto L353;
L353:;{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x6),0x17);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=modu(r4,sx(n4),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,-sx(1),0x17);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=modu(r4,-sx(1),0x17);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_34e_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=820;}
goto L353;
L353:;{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_34e_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=820;}
goto L353;
L353:;{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0x1f);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0x1f);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_34e_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=820;}
goto L353;
L353:;{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_34e_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=820;}
goto L353;
L353:;{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0xf);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0xf);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_351(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=823;}
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_351_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=823;}
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x6),0x17);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=modu(r4,sx(n4),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,-sx(1),0x17);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=modu(r4,-sx(1),0x17);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_351_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=823;}
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_351_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=823;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0x1f);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0x1f);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_351_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=823;}
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_351_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=823;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0xf);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{x0=858;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0xf);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_35a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_35a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=modu(r4,sx(n4),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,-sx(1),0x17);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=modu(r4,-sx(1),0x17);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_35a_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0x1f);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_35a_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n4=(5)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2384<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0xf);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_360(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=(r4-1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_360_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=modu(r4,sx(n4),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,-sx(1),0x17);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=modu(r4,-sx(1),0x17);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_360_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0x1f);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_360_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{int t1=sx(r4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r1)];a=((i64)y1<<32);x1=t1;}
{r4=wrap(r4,(int)n4,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=2097152;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);a=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{r4=wrap(r4,-1,0xf);a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[toy(r0)]=t1;}
{int t1=lim(a);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_370(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r4=(r4-1)&0xffffff;b=((i64)x0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);X[tox(r4)]=t1;}
{int t1=lim(b);Y[toy(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_370_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r4=modu(r4,-sx(1),0x17);b=((i64)x0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);X[tox(r4)]=t1;}
{int t1=lim(b);Y[toy(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_370_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r4=wrap(r4,-1,0x1f);b=((i64)x0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);X[tox(r4)]=t1;}
{int t1=lim(b);Y[toy(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_370_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r4=wrap(r4,-1,0xf);b=((i64)x0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);X[tox(r4)]=t1;}
{int t1=lim(b);Y[toy(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_375(State& S){
int x0=S.x0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=892;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_375_2(State& S){
int x0=S.x0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{x0=892;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_375_3(State& S){
int x0=S.x0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=892;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_375_4(State& S){
int x0=S.x0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{x0=892;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_375_5(State& S){
int x0=S.x0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{x0=892;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_375_6(State& S){
int x0=S.x0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{x0=892;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37c(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=(r4+n4)&0xffffff;r3=(r3+n3)&0xffffff;fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,0);return;}
if(fz<0)goto L3ae;
{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=(r3-n3)&0xffffff;}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,0);return;
L3ae:;{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=(r3-n3)&0xffffff;}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=(r4+n4)&0xffffff;r3=(r3+n3)&0xffffff;fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,1);return;}
if(fz<0)goto L3ae;
{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=(r3-n3)&0xffffff;}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,1);return;
L3ae:;{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=(r3-n3)&0xffffff;}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x17);a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=modu(r4,sx(1),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x17);x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(n0),0x17);b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=modu(r4,sx(n4),0x17);r3=wrap(r3,(int)n3,0xf);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,2);return;}
if(fz<0)goto L3ae;
{r4=modu(r4,-sx(n4),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=modu(r0,-sx(n0),0x17);}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,2);return;
L3ae:;{r4=modu(r4,-sx(n4),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=modu(r0,-sx(n0),0x17);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=(r4+n4)&0xffffff;r3=wrap(r3,(int)n3,0xf);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,3);return;}
if(fz<0)goto L3ae;
{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,3);return;
L3ae:;{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,1,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x1f);x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,(int)n0,0x1f);b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=wrap(r4,(int)n4,0x1f);r3=modu(r3,sx(n3),0x17);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,4);return;}
if(fz<0)goto L3ae;
{r4=wrap(r4,-(int)n4,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0x1f);}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,4);return;
L3ae:;{r4=wrap(r4,-(int)n4,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0x1f);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=(r4+n4)&0xffffff;r3=modu(r3,sx(n3),0x17);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,5);return;}
if(fz<0)goto L3ae;
{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,5);return;
L3ae:;{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0xf);a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,1,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,(int)n0,0xf);b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=wrap(r4,(int)n4,0xf);r3=wrap(r3,(int)n3,0x7);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,6);return;}
if(fz<0)goto L3ae;
{r4=wrap(r4,-(int)n4,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0xf);}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0x7);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,6);return;
L3ae:;{r4=wrap(r4,-(int)n4,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0xf);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0x7);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=(r4+n4)&0xffffff;r3=modu(r3,sx(n3),0x17);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,9);return;}
if(fz<0)goto L3ae;
{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,9);return;
L3ae:;{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=(r4+n4)&0xffffff;r3=wrap(r3,(int)n3,0xf);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,10);return;}
if(fz<0)goto L3ae;
{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,10);return;
L3ae:;{r4=(r4-n4)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=(r0-n0)&0xffffff;{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x17);a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=modu(r4,sx(1),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x17);x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(n0),0x17);b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=modu(r4,sx(n4),0x17);r3=wrap(r3,(int)n3,0xf);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,11);return;}
if(fz<0)goto L3ae;
{r4=modu(r4,-sx(n4),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=modu(r0,-sx(n0),0x17);}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,11);return;
L3ae:;{r4=modu(r4,-sx(n4),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=modu(r0,-sx(n0),0x17);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0xf);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0xf);a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,1,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,(int)n0,0xf);b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=wrap(r4,(int)n4,0xf);r3=wrap(r3,(int)n3,0x7);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,12);return;}
if(fz<0)goto L3ae;
{r4=wrap(r4,-(int)n4,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0xf);}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0x7);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,12);return;
L3ae:;{r4=wrap(r4,-(int)n4,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0xf);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=wrap(r3,-(int)n3,0x7);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_37d_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;x0=t1;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y0=t3;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,1,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x1f);x1=t2;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,(int)n0,0x1f);b=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=y0;u32 t4=r3;r4=wrap(r4,(int)n4,0x1f);r3=modu(r3,sx(n3),0x17);fz=fe=a;fv=0;x0=t2;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r1,13);return;}
if(fz<0)goto L3ae;
{r4=wrap(r4,-(int)n4,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0x1f);}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,13);return;
L3ae:;{r4=wrap(r4,-(int)n4,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t2;x0=t3;}
{r0=wrap(r0,-(int)n0,0x1f);{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r3=modu(r3,-sx(n3),0x17);}
{int t1=sx(b>>32);y0=t1;}
{int t1=X[0xd];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y1;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{int t1=X[0xc];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0xf]=t1;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{int t1=X[atx(r5)];int t2=lim(b);u32 t3=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,1,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(n4),0x17);r2=wrap(r2,1,0x7);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(1),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0x1f);r2=wrap(r2,1,0x7);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0xf);r2=wrap(r2,1,0x7);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,1,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(n4),0x17);r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0xf);r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d1_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=1037;}
goto L3d6;
L3d6:;{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(1),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0x1f);r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,1,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(n4),0x17);r2=wrap(r2,1,0x7);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(1),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0x1f);r2=wrap(r2,1,0x7);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0xf);r2=wrap(r2,1,0x7);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,1,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(n4),0x17);r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+1)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0xf);r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d4_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=893;}
{x0=893;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(r3);r2=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);a=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(1),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r4=wrap(r4,(int)n4,0x1f);r2=agu(r2,sx(1),m2);b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
for(int q=7;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;}}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=977;}
goto L3eb;
L3eb:;{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=977;}
goto L3eb;
L3eb:;{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x6),0x17);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x1),0x17);}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=modu(r4,sx(n4),0x17);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e6_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=977;}
goto L3eb;
L3eb:;{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e6_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=977;}
goto L3eb;
L3eb:;{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0x1f);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0x1f);}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e6_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=977;}
goto L3eb;
L3eb:;{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e6_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=977;}
goto L3eb;
L3eb:;{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0xf);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0xf);}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0xf);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=980;}
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=980;}
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x6),0x17);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x1),0x17);}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=modu(r4,sx(n4),0x17);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e9_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=980;}
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e9_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=980;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0x1f);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0x1f);}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e9_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=980;}
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3e9_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=980;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x6,0xf);}int t2=X[atx(t1)];x1=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;y1=8383575;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0xf);}Y[toy(t2)]=t1;}
{x0=1014;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0xf);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3f6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3f6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=modu(r4,sx(n4),0x17);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3f6_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3f6_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(256)&0xffffff;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0xf);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ff(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ff_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=modu(r4,sx(n4),0x17);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ff_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ff_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{n4=(3)&0xffffff;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=((i64)x1<<32);y1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=wrap(r4,(int)n4,0xf);Y[toy(t2)]=t1;}
{int t1=lim(b),t2=lim(a);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x17);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r2=wrap(r2,1,0x7);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,1,0x1f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r2=wrap(r2,1,0x7);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r2=(r2+1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0xf);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,1,0xf);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r2=wrap(r2,1,0x7);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=wrap(r2,(int)n2,0x7);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x7);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r2=agu(r2,sx(1),m2);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x17);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r2=agu(r2,sx(1),m2);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0xf);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,1,0xf);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r2=agu(r2,sx(1),m2);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_40d_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;y0=t4;}
{int t1=Y[aty(r3)];x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);b=((i64)x0<<32);r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);n5=(t2)&0xffffff;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,1,0x1f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xf];y0=t1;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0xc];set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(a>>32);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{int t1=x0;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r2=agu(r2,sx(1),m2);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);X[tox(t2)]=t1;}
{int t1=sx(b>>32);a=((i64)y0<<32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r5=(r5+1)&0xffffff;r2=agu(r2,sx(n2),m2);fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,-sx(1),m2);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=lim(b);Y[toy(r2)]=t1;}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r5=r5;S.r7=r7;S.n0=n0;S.n5=n5;S.m0=m0;S.m1=m1;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r5=S.r5;r7=S.r7;n0=S.n0;n5=S.n5;m0=S.m0;m1=S.m1;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_436(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2b82=0;int lc486=0;
{a=0;fz=fe=0;fv=0;x0=1746;}
{int t1=x0;X[0x10]=t1;}
{int t1=lim(a);X[0x6eb]=t1;}
goto L43e;
L43c:;{int t1=sx(r0);X[0x10]=t1;}
{SPILL;f_4df(S);FILL;}
L43e:;{int t1=S.pread(0xffffef);a=(i64)(t1)<<32;}
{int t1=X[0x5];x0=t1;}
{int t1=X[0x10];set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{set1(a,(int)(a>>32)&(63));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)53<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L458;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
if(fz!=0)goto L43c;
{bool c=(X[0x6]>>1&1);if(c)goto L466;}
SPILL;return;
L458:;{a=0;fz=fe=0;fv=0;n5=(62)&0xffffff;}
{x1=5646;}
{int t1=lim(a);X[0x6eb]=t1;}
goto L461;
L45e:;{int t1=x1;u32 t2=r5;{u32&r=t2;r=(r+n5)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2b7b(S);FILL;}
L461:;{int t1=X[atx(r0)];a=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{int t1=X[atx(r0)];b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;fz=fe=b;fv=0;X[tox(t2)]=t1;}
if(fz!=0)goto L45e;
SPILL;return;
L466:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n5=(62)&0xffffff;}
{x0=5646;}
{int t1=lim(a);X[0x6eb]=t1;}
goto L471;
L46e:;{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz==0)goto L47c;
L471:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
if(fz!=0)goto L46e;
{int v=X[0x6];fc=v>>1&1;X[0x6]=sx(v&~0x2);}
SPILL;return;
L47c:;{int t1=X[0x10];b=(i64)(t1)<<32;}
{n0=(2)&0xffffff;}
{int t1=lim(b);a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{{u64 q=((i64)1772<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;n5=(62)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r-0x1)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
lc486=sx(b>>32)&0xffffff;if(!lc486)goto L48a;
L488:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;} E486:if(--lc486>0)goto L488;
L48a:;{a=0;fz=fe=0;fv=0;x0=5646;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+n5)&0xffffff;}set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
goto L2b7b;
L2b7b:;{b=0;fz=fe=0;fv=0;r7=(12062)&0xffffff;}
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
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_44a(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc452=0;
{r0=(50494)&0xffffff;}
{a=0;fz=fe=0;fv=0;n0=(261)&0xffffff;}
{x0=5646;}
{r1=(1746)&0xffffff;}
lc452=25;if(!lc452)goto L457;
L454:;{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E452:if(--lc452>0)goto L454;
L457:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r0=r0;S.r5=r5;S.r7=r7;S.n0=n0;S.n5=n5;S.m0=m0;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r0=S.r0;r5=S.r5;r7=S.r7;n0=S.n0;n5=S.n5;m0=S.m0;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_47c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2b82=0;int lc486=0;
{int t1=X[0x10];b=(i64)(t1)<<32;}
{n0=(2)&0xffffff;}
{int t1=lim(b);a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{{u64 q=((i64)1772<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;n5=(62)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r-0x1)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
lc486=sx(b>>32)&0xffffff;if(!lc486)goto L48a;
L488:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;} E486:if(--lc486>0)goto L488;
L48a:;{a=0;fz=fe=0;fv=0;x0=5646;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+n5)&0xffffff;}set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
goto L2b7b;
L2b7b:;{b=0;fz=fe=0;fv=0;r7=(12062)&0xffffff;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_490(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{b=(i64)(983040)<<32;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;x0=t1;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r3=r3;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r3=S.r3;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r3=S.r3;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=((i64)x0<<32);r3=(1746)&0xffffff;}
{b=(i64)(327680)<<32;}
L4a7:;{int t1=X[atx(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L4ae;
{int t1=x0;u32 t2=r3;r3=(r3+1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz==0)goto L4ae;
{int t1=X[atx(r3)];x0=t1;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz!=0)goto L4a7;
L4ae:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r3=r3;S.r5=r5;S.n3=n3;S.n5=n5;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r3=S.r3;r5=S.r5;n3=S.n3;n5=S.n5;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4af(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r3=S.r3;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r3=(1746)&0xffffff;}
{int t1=sx(r1);x1=t1;}
{n5=(62)&0xffffff;}
{n3=(2)&0xffffff;}
{y0=5647;}
L4b6:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
if(fz==0)goto L4c6;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L4b6;


goto L4bf;
L4be:;{int t1=x0;u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;}
L4bf:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3-1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
if(fz==0)goto L4c5;
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L4be;
L4c5:;{int t1=x1;X[tox(r3)]=t1;}
L4c6:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.n5=n5;S.n7=n7;S.m1=m1;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;n5=S.n5;n7=S.n7;m1=S.m1;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 n5=S.n5;u32 n7=S.n7;u32 m1=S.m1;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2b82=0;int lc4cc=0;
{a=0;fz=fe=0;fv=0;r7=(50494)&0xffffff;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;n7=(261)&0xffffff;}
{int t1=sx(a>>32);r1=(t1)&0xffffff;}
lc4cc=S.voices;if(!lc4cc)goto L4d4;
L4ce:;{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=(r1+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+n7)&0xffffff;set0(b,t2);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n5=(324)&0xffffff;}
if((fz<0)!=fv){a=b;r2=r1;}
if((fz<0)!=fv){r5=r7;} E4cc:if(--lc4cc>0)goto L4ce;
L4d4:;{int t1=sx(r5);a=0;fz=fe=0;fv=0;r7=(t1)&0xffffff;}
{int t1=sx(r2);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;x0=t1;}
{r5=(r5-n5)&0xffffff;b=0;fz=fe=0;fv=0;}
{r7=(r7-n7)&0xffffff;}
{int t1=x1;u32 t2=r7;r7=(r7+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r7;r7=(r7-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0xab)&0xffffff;}X[tox(t2)]=t1;}
goto L2b7b;
L2b7b:;{b=0;fz=fe=0;fv=0;r7=(12062)&0xffffff;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4df(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc4f2=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{u32 t1=r5;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(b>>32);fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L4eb;
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x0<<32);y0=8323072;}
{int t1=X[atx(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r1)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L4eb;
{int t1=x0;a=0;fz=fe=0;fv=0;X[tox(r1)]=t1;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
L4eb:;{int t1=sx(r5);X[0x14]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{r7=(4)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=X[0x2a];a=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
lc4f2=24;if(!lc4f2)goto L4f6;
L4f4:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r7;r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r7;r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;} E4f2:if(--lc4f2>0)goto L4f4;
L4f6:;{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;a=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
if(fz==0)goto L51c;
{u32 t1=r1;{u32&r=t1;r=(r+0x39)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x38)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{r2=(5832)&0xffffff;}
{int t1=sx(b>>32);n2=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{bool c=(x1>>1&1);if(c)goto L513;}
{r2=(r2-n2)&0xffffff;}
{int t1=Y[aty(r2)];a=((i64)y1<<32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
goto L51a;
L513:;{fz=fe=a;fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=13;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r5;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=-65536;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
L51a:;{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y1=t1;}
L51c:;{int t1=sx(r1);X[0x13]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=9;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x180)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x1a7)&0xffffff;}X[tox(t2)]=t1;}
y1=sx(y1+S.lean[((r5&0xffffff)-0xc500)/0x106%25]);{r1=(r1+1)&0xffffff;}
{n1=(12)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0x5]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xf]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xa]=t1;}
{int v=X[atx(r5)];fc=v>>23&1;X[tox(r5)]=sx(v&~0x800000);}
if(fc){SPILL;f_796(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{n6=(246)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{n7=(20)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{r6=(r6+n6)&0xffffff;}
{n6=(2)&0xffffff;}
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc4f2=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{int t1=X[0x2a];a=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
lc4f2=24;if(!lc4f2)goto L4f6;
L4f4:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r7;r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r7;r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;} E4f2:if(--lc4f2>0)goto L4f4;
L4f6:;{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;a=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
if(fz==0)goto L51c;
{u32 t1=r1;{u32&r=t1;r=(r+0x39)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x38)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{r2=(5832)&0xffffff;}
{int t1=sx(b>>32);n2=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{bool c=(x1>>1&1);if(c)goto L513;}
{r2=(r2-n2)&0xffffff;}
{int t1=Y[aty(r2)];a=((i64)y1<<32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
goto L51a;
L513:;{fz=fe=a;fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=13;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r5;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=-65536;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
L51a:;{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y1=t1;}
L51c:;{int t1=sx(r1);X[0x13]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=9;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x180)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x1a7)&0xffffff;}X[tox(t2)]=t1;}
y1=sx(y1+S.lean[((r5&0xffffff)-0xc500)/0x106%25]);{r1=(r1+1)&0xffffff;}
{n1=(12)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0x5]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xf]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xa]=t1;}
{int v=X[atx(r5)];fc=v>>23&1;X[tox(r5)]=sx(v&~0x800000);}
if(fc){SPILL;f_796(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{n6=(246)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{n7=(20)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{r6=(r6+n6)&0xffffff;}
{n6=(2)&0xffffff;}
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_500(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
if(fz==0)goto L51c;
{u32 t1=r1;{u32&r=t1;r=(r+0x39)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x38)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{r2=(5832)&0xffffff;}
{int t1=sx(b>>32);n2=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{bool c=(x1>>1&1);if(c)goto L513;}
{r2=(r2-n2)&0xffffff;}
{int t1=Y[aty(r2)];a=((i64)y1<<32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
goto L51a;
L513:;{fz=fe=a;fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=13;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r5;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=-65536;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
L51a:;{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y1=t1;}
L51c:;{int t1=sx(r1);X[0x13]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=9;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x180)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x1a7)&0xffffff;}X[tox(t2)]=t1;}
y1=sx(y1+S.lean[((r5&0xffffff)-0xc500)/0x106%25]);{r1=(r1+1)&0xffffff;}
{n1=(12)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0x5]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xf]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xa]=t1;}
{int v=X[atx(r5)];fc=v>>23&1;X[tox(r5)]=sx(v&~0x800000);}
if(fc){SPILL;f_796(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{n6=(246)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{n7=(20)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{r6=(r6+n6)&0xffffff;}
{n6=(2)&0xffffff;}
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_510(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{int t1=Y[aty(r2)];a=((i64)y1<<32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
goto L51a;
L51a:;{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y1=t1;}
{int t1=sx(r1);X[0x13]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=9;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x180)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x1a7)&0xffffff;}X[tox(t2)]=t1;}
y1=sx(y1+S.lean[((r5&0xffffff)-0xc500)/0x106%25]);{r1=(r1+1)&0xffffff;}
{n1=(12)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0x5]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xf]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xa]=t1;}
{int v=X[atx(r5)];fc=v>>23&1;X[tox(r5)]=sx(v&~0x800000);}
if(fc){SPILL;f_796(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{n6=(246)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{n7=(20)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{r6=(r6+n6)&0xffffff;}
{n6=(2)&0xffffff;}
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_520(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=9;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x180)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x1a7)&0xffffff;}X[tox(t2)]=t1;}
y1=sx(y1+S.lean[((r5&0xffffff)-0xc500)/0x106%25]);{r1=(r1+1)&0xffffff;}
{n1=(12)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0x5]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xf]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xa]=t1;}
{int v=X[atx(r5)];fc=v>>23&1;X[tox(r5)]=sx(v&~0x800000);}
if(fc){SPILL;f_796(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{n6=(246)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{n7=(20)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{r6=(r6+n6)&0xffffff;}
{n6=(2)&0xffffff;}
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_540(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xf]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=17;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xa]=t1;}
{int v=X[atx(r5)];fc=v>>23&1;X[tox(r5)]=sx(v&~0x800000);}
if(fc){SPILL;f_796(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{n6=(246)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{n7=(20)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{r6=(r6+n6)&0xffffff;}
{n6=(2)&0xffffff;}
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_560(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=-4784128;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(12)&0xffffff;}
{int t1=lim(a);Y[0xa]=t1;}
{int v=X[atx(r5)];fc=v>>23&1;X[tox(r5)]=sx(v&~0x800000);}
if(fc){SPILL;f_796(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{n6=(246)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{n7=(20)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{r6=(r6+n6)&0xffffff;}
{n6=(2)&0xffffff;}
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_570(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc574=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{r7=(r7+n7)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
lc574=4;if(!lc574)goto L57c;
L576:;{int t1=X[atx(r1)];x1=t1;}
{int t1=X[atx(r2)];b=((i64)x1<<32);x0=t1;}
{SPILL;S.call(r3,0);FILL;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+n6)&0xffffff;r3=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E574:if(--lc574>0)goto L576;
L57c:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=b;fv=0;r7=(t2)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_580(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc582=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{a=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
lc582=sx(b>>32)&0xffffff;if(!lc582)goto L58b;
L584:;{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];x1=t1;y0=t2;}
if(fz!=0){b=((i64)y0<<32);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r7=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(r2)]=t3;} E582:if(--lc582>0)goto L584;
L58b:;{int t1=sx(r5);r1=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xa2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;n1=(163)&0xffffff;}
if(fz==0)goto L59d;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_590(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc595=0;int lc5d4=0;int lc5f3=0;
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r2=(t2)&0xffffff;}
{r4=(54)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;r3=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
lc595=sx(b>>32)&0xffffff;if(!lc595)goto L59d;
L597:;{int t1=X[atx(r3)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r0=(t2)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r3=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r2)]=t1;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];a=(i64)(t1)<<32;} E595:if(--lc595>0)goto L597;
L59d:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{int t1=Y[0x4];y0=t1;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(5)&0xffffff;}
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc5d4=0;int lc5f3=0;
{int t1=Y[0xf];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(172)&0xffffff;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{int t1=Y[aty(r7)];x0=t1;}
{int t1=lim(a);a=((i64)x0<<32);Y[0xa]=t1;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0xf]=t1;}
{r3=(r3+n3)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{int t1=lim(a);Y[toy(r7)]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(10)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{r7=(15)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r3);X[0xa]=t1;}
{SPILL;S.call(r0,0);FILL;}
{int t1=X[0xa];r3=(t1)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=Y[0x20];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{r1=(1408)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;Y[0x1b]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;int lc5d4=0;int lc5f3=0;
{if(a>=b){b=a;fc=0;}else fc=1;r7=(24)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);Y[0x20]=t1;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[0x1b];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1408)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r0=(t2)&0xffffff;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r2=(t2)&0xffffff;}
{a=(i64)(1408)<<32;}
{int t1=X[atx(r3)];x0=t1;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
{r7=(29)&0xffffff;}
if(fz!=0)goto L5f8;
{r4=(1424)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
lc5d4=8;if(!lc5d4)goto L5dc;
L5d6:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E5d4:if(--lc5d4>0)goto L5d6;
L5dc:;{r1=(r1-1)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L5f8:;{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc5f3=0;
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1424)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x21];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(2176)&0xffffff;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1+1)&0xffffff;x1=t2;y0=t3;}
{int t1=lim(b);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;}
lc5f3=16;if(!lc5f3)goto L5f7;
L5f5:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;x1=t2;Y[toy(t4)]=t3;} E5f3:if(--lc5f3>0)goto L5f5;
L5f7:;goto L620;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;
{SPILL;S.call(r0,0);FILL;}
{u32 t1=r3;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=Y[0x20];b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r5=(1424)&0xffffff;}
{SPILL;S.call(r0,0);FILL;}
{int t1=Y[0x22];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_600(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc618=0;
{if(a>=b){b=a;fc=0;}else fc=1;r1=(1408)&0xffffff;}
{y0=-8388608;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[0x1c];a=((i64)y0*y0<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=X[0x12];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(1424)&0xffffff;}
{m5=(32771)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{int t1=Y[0x21];b=((i64)x0*y1<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);a=((i64)y0*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);b=((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[0x14];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n3=(186)&0xffffff;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;r4=(2176)&0xffffff;}
{int t1=lim(a);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);x0=t2;y0=t4;}
lc618=16;if(!lc618)goto L620;
L61a:;{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r5=wrap(r5,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r5=wrap(r5,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E618:if(--lc618>0)goto L61a;
L620:;{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_620(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0x13];r2=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r3=(r3+n3)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x194)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[atx(r3)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_628(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r4=(t2)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(2176)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;r5=(t2)&0xffffff;}
SPILL;S.call(r4,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_62e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc63e=0;
{u32 t1=r3;int t2=X[atx(t1)];int t3=lim(a);r3=(r3+1)&0xffffff;x1=t2;y0=t3;}
{u32 t1=r2;{u32&r=t1;r=(r+0x195)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(b);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[0x12];fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;r2=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)x0<<32);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r4=(1600)&0xffffff;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r2;r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{r4=(2208)&0xffffff;}
{int t1=y1;x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y0=t2;}
{int t1=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
lc63e=16;if(!lc63e)goto L64a;
L640:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=lim(a);u32 t2=r5;u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;Y[toy(t2)]=t1;}
{int t1=Y[aty(r4)];b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;b=(i64)(t2)<<32;} E63e:if(--lc63e>0)goto L640;
L64a:;goto L795;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_640(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=lim(a);u32 t2=r5;u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;Y[toy(t2)]=t1;}
{int t1=Y[aty(r4)];b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;b=(i64)(t2)<<32;}
goto L795;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_64b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc66d=0;int lc66f=0;int lc68b=0;int lc6a9=0;
{x0=1651;}
{x1=1624;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8)&0xffffff;}r0=((int)t1)&0xffffff;}
{y0=256;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-1)&0xffffff;}r3=t2;X[tox(t2)]=t1;}
{int t1=y0;Y[toy(r4)]=t1;}
{int t1=sx(r0);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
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
}
