// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's reverb, taken out of its translated synthesis program (vault_biofield_core*.cpp) by a tool.
// Never edited by hand. Addresses are the program's own; its memories are folded to the parts these two routines touch.
using i64=int64_t;using u64=uint64_t;using u32=uint32_t;
struct State{
  i64 a=0,b=0,fz=0,fe=0;int x0=0,x1=0,y0=0,y1=0;int fv=0,fc=0;
  u32 r0=0,r1=0,r2=0,r3=0,r4=0,r5=0,r6=0,r7=0,n0=0,n1=0,n2=0,n3=0,n4=0,n5=0,n6=0,n7=0;
  u32 m0=0xffffff,m1=0xffffff,m2=0xffffff,m3=0xffffff,m4=0xffffff,m5=0xffffff,m6=0xffffff,m7=0xffffff;
  int X[0x1000]={},Y[0x10000]={};
};
// X: 0x000 .. 0xfff, and 0xc400 .. 0xc4ff at 0x400. Y: the delay line, 0x10000 .. 0x15fff, at 0; what is below 0x10000 at 0x8000 and on.
static inline u32 atx(u32 r){return r&0xfff;}static inline u32 aty(u32 r){return (r&0x7fff)|((~r>>1)&0x8000);}
static inline u32 tox(u32 r){return atx(r);}static inline u32 toy(u32 r){return aty(r);}
static inline int sx(i64 v){return (int)((u32)v<<8)>>8;}
static inline int lim(i64 v){int s=(int)(v>>32);return s<-0x800000?-0x800000:s>0x7fffff?0x7fffff:s;}
static inline void set1(i64&d,int v){d=(d&(i64)0xff000000ffffffffull)|((i64)(v&0xffffff)<<32);}
static inline void set0(i64&d,int v){d=(d&(i64)0xffffffff000000ffull)|((i64)(v&0xffffff)<<8);}
static inline i64 rnd(i64 v,int s){i64 r=0x80000000ll>>s,m=r*2-1;v=(i64)((u64)v+(u64)r);if(!(v&m))v&=~(r*2);return v&~m&~255ll;}
static inline u32 modu(u32 r,int n,u32 m){u32 k=m;k|=k>>1;k|=k>>2;k|=k>>4;k|=k>>8;const u32 lo=r&~k,hi=lo+m;u32 q=r+(u32)n;const int md=(n&(int)k)?(int)m+1:0;if(q<lo)q+=md;if(q>hi)q-=md;return q&0xffffff;}
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1f40(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1f4d=0;int lc1f5c=0;int lc1f73=0;int lc1f7e=0;int lc1f87=0;int lc1f94=0;int lc1fac=0;
{int t1=X[atx(r4)];r3=(t1)&0xffffff;}
{m3=(24575)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=X[atx(r4)];x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r4)];x0=t1;}
{n4=(3)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x1=t1;}
{int t1=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
lc1f4d=15;if(!lc1f4d)goto L1f54;
L1f4f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);int t2=y1;u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x1=t1;Y[toy(t3)]=t2;}
{int t1=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;} E1f4d:if(--lc1f4d>0)goto L1f4f;
L1f54:;{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4-1)&0xffffff;r3=modu(r3,sx(1),0x5fff);x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=lim(a),t3=lim(b);r4=(r4-1)&0xffffff;X[tox(t1)]=t2;Y[toy(t1)]=t3;}
{r7=(50176)&0xffffff;}
{int t1=sx(r3);u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r3);r1=(t1)&0xffffff;}
{int t1=sx(m3);m1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n1=(t2)&0xffffff;}
lc1f5c=6;if(!lc1f5c)goto L1f72;
L1f5e:;{r1=modu(r1,-sx(n1),0x5fff);}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x5fff);a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x5fff);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n1=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E1f5c:if(--lc1f5c>0)goto L1f5e;
L1f72:;{int t1=sx(n1);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
lc1f73=6;if(!lc1f73)goto L1f85;
L1f75:;{int t1=sx(r3);r1=(t1)&0xffffff;}
{int t1=X[atx(r4)];n3=(t1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=Y[aty(r4)];y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x1=t2;}
{r3=modu(r3,sx(n3),0x5fff);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);x0=t2;y0=t4;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=x0;fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
lc1f7e=15;if(!lc1f7e)goto L1f83;
L1f80:;{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r5=(r5-1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r3;r5=(r5+1)&0xffffff;r3=modu(r3,sx(1),0x5fff);fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;} E1f7e:if(--lc1f7e>0)goto L1f80;
L1f83:;{r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=lim(b);int t2=lim(a);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);X[tox(r5)]=t1;Y[toy(t3)]=t2;} E1f73:if(--lc1f73>0)goto L1f75;
L1f85:;{r5=(50176)&0xffffff;}
lc1f87=12;if(!lc1f87)goto L1fa0;
L1f89:;{r7=(50256)&0xffffff;}
{int t1=Y[aty(r4)];y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(r3);r1=(t1)&0xffffff;}
{int t1=X[atx(r4)];n3=(t1)&0xffffff;}
{int t1=Y[aty(r4)];x1=t1;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);a=(i64)(t2)<<32;y0=t4;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];int t3=y0;u32 t4=r5;r3=modu(r3,sx(n3),0x5fff);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x1=t2;Y[toy(t4)]=t3;}
lc1f94=7;if(!lc1f94)goto L1f9c;
L1f96:;{int t1=lim(a);int t2=lim(a);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;Y[toy(t3)]=t2;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;y0=t4;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);int t2=lim(b);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;Y[toy(t3)]=t2;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;b=(i64)(t2)<<32;y0=t4;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E1f94:if(--lc1f94>0)goto L1f96;
L1f9c:;{int t1=lim(a);int t2=lim(a);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;Y[toy(t3)]=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;}
{int t1=lim(b);u32 t2=r3;r3=modu(r3,sx(1),0x5fff);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E1f87:if(--lc1f87>0)goto L1f89;
L1fa0:;{r5=(50176)&0xffffff;}
{r1=(50176)&0xffffff;}
{m5=(191)&0xffffff;}
{m1=(95)&0xffffff;}
{n1=(16)&0xffffff;}
{n5=(16)&0xffffff;}
{int t1=sx(m0);m3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(t1)&0xffffff;}
lc1fac=16;if(!lc1fac)goto L1fc0;
L1fae:;{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(1),0xbf);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(n1),0x5f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r7;r1=modu(r1,sx(1),0x5f);r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;a=(i64)(t4)<<32;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;} E1fac:if(--lc1fac>0)goto L1fae;
L1fc0:;{int t1=sx(m0);m5=(t1)&0xffffff;}
{int t1=sx(m0);m1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_22e8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2329=0;int lc2348=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(a,254);}
{fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;y0=-8388608;}
{{i64 s=a;int n=32;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x1=t1;}
{b=-((i64)x1*x0<<9);fv=0;fz=fe=b;x1=0;}
{int t1=y1;u32 t2=r5;r5=(r5+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{r2=(7642)&0xffffff;}
{u32 t1=r5;int t2=lim(a),t3=lim(b);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[toy(t1)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r5;int t3=Y[aty(r2)];r5=(r5+1)&0xffffff;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{set1(a,192);}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n4=(3)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r5)]=t1;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;set0(a,206);}
{fv=__builtin_add_overflow(a,((i64)x0*11<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);fz=fe=b;fv=0;x0=t1;}
{int t1=lim(a);x1=t1;}
if(fz<0)goto L2319;
{fv=__builtin_add_overflow(a,((i64)x0*3000<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;n7=(0)&0xffffff;}
goto L231c;
L2319:;{fv=__builtin_add_overflow(a,((i64)x0*-206<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;n7=(0)&0xffffff;}
L231c:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(5000)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(7648)&0xffffff;}
if((fz<0)!=fv){b=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(-8388608)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;y1=t2;}
{r4=(r4+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;x1=t1;}
lc2329=6;if(!lc2329)goto L232f;
L232b:;{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set0(b,t2);}
{u32 t1=r4;int t2=x1,t3=x0;r4=(r4-1)&0xffffff;X[tox(t1)]=t2;Y[toy(t1)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=sx(b>>32),t3=sx(b>>8);r4=(r4+n4)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[toy(t1)]=t3;} E2329:if(--lc2329>0)goto L232b;
L232f:;{b=(i64)(20695)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(0)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(a,2653);}
{fv=__builtin_add_overflow(a,((i64)x0*72<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n6=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){a=b;}
{set1(b,127);}
{u32 t1=r0;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(7660)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;n1=(t1)&0xffffff;}
{set1(b,128);}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);y0=t1;}
{b=((i64)y0*y0<<9);fv=0;fz=fe=b;n2=(7980)&0xffffff;}
{int t1=lim(b);x1=t1;}
lc2348=12;if(!lc2348)goto L235b;
L234a:;{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;b=0;fz=fe=0;fv=0;y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t2;}
{set0(a,0);}
{b=((i64)y1*x1<<9);fv=0;fz=fe=b;y0=7684;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=sx(a>>32),t3=sx(a>>8);r4=(r4-1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t1)]=t2;Y[toy(t1)]=t3;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{int t1=sx(n7);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=sx(b>>8);b=((i64)y0<<32);y1=t1;}
{int t1=Y[aty(r3)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=sx(n1);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);a=((i64)y1*y0<<9);fv=0;fz=fe=a;n7=(t1)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;X[tox(t1)]=t2;Y[toy(t1)]=t3;} E2348:if(--lc2348>0)goto L234a;
L235b:;{int t1=sx(n7);a=(i64)(t1)<<32;}
{int t1=sx(n6);b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(n2);u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
constexpr u32 TablesAt=0x1dda;
const int Tables[] = {
470,1545,358,442,758,100,3491840,50256,2304000,50256,3676160,50272,2486272,50272,5693440,50288,4515840,50288,596316,6157659,577080,6362915,634788,5784468,654024,5614336,682237,
5382165,701473,5234573,724556,5067808,705320,5206021,759822,4832593,779058,4713270,796584,4609570,777348,4723637,8388607,8208857,8032956,7860830,7692387,7527559,7366255,7208415,
7053947,6902801,6754885,6610139,6468498,6329893,6194257,6061524,5931643,5804539,5680161,5558443,5439341,5322781,5208730,5097120,4987900,4881012,4776423,4674074,4573922,4475910,
4380003,4286151,4194304,32513,1077312,3427392,32576,2644034,32608,2816,32512,32513,32639,7681,32576,7936,32512,32512,32512,32512,1077312,3427392,32576,2644034,32608,2816,32512,
32513,32639,7683,32576,7936,32512,32512,32512,32512,1077300,3427392,32576,2644034,32608,2816,32512,1025,32639,7685,32576,32512,32512,32512,32512,32512,256,7682,32576,256,256,1280,
256,768,32532,32512,32512,32512,32639,32512,32639,32512,32639,32512,32512,32512,32576,32512,32512,32512,1280,1281,32512,32512,2817,32639,32576,32512,32512,3072,32512,32512,32512,
32576,32576,32576,7681,32576,2816,32512,32576,7681,32576,32512,2817,32639,32576,32512,32512,3072,32512,32512,32512,32576,32576,32576,7680,32576,2816,32512,32576,7683,32576,32512,
256,66307,32512,32512,32639,32626,7685,32576,32512,32512,32512,1281,32512,32532,32576,32576,32512,32639,32639,32639,32639,32639,32639,32639,32639,32639,32639,2056,32512,32565,32576,
32612,32512,32576,32612,32512,32612,32622,32512,32527,32576,32639,32639,1280,32562,32576,256,256,32512,32512,32576,32512,32512,32576,32512,1280,32552,32576,256,256,32512,32512,
32576,32512,32512,32576,32512,1280,32542,32576,256,256,32512,32512,32576,32512,32512,32576,32513,32512,32576,32512,32512,32639,32562,32512,32512,32639,32512,32512,32512,32512,32576,
32512,32512,32639,32564,32639,32512,32639,32512,32512,32512,32512,32576,32512,32512,32576,32576,32576,32576,32576,32576,32512,32512,32512,32576,32512,32512,32576,32576,32576,32576,
32576,32576,32512,32512,32513
};
