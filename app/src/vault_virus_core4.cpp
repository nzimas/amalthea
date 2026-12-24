// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28c90_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28c90;
L128:;SPILL;return;
L28c09:;{int t1=X[0x28af4];x0=t1;}
{int t1=X[0x28aeb];y1=t1;}
{int t1=X[0x28aea];a=((i64)y1<<32);y0=t1;}
{int t1=X[0x28ae6];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=X[0x28af2];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x1=t1;}
{int t1=X[0x28aec];{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{int t1=lim(b);X[0x28ae6]=t1;}
{int t1=y0;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x28aeb]=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=0;}
{int t1=x0;X[0x28aea]=t1;}
{int t1=lim(a);int t2=lim(a);x1=t1;X[0x28aec]=t2;}
{int t1=X[0x28ada];a=(i64)(t1)<<32;}
{{i64 s=a;int n=13;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y0<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y0<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=X[0x28ae6];b=(i64)(t1)<<32;}
{int t1=sx(a>>8);y1=t1;}
{int t1=sx(a>>8);a=((i64)y1*x1<<9);fv=0;fz=fe=a;X[0x28aed]=t1;}
{{i64 s=a;int n=13;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x28ae4]=t1;}
{int t1=sx(b>>8);X[0x28ae5]=t1;}
{int t1=X[0x28aeb];x0=t1;}
{int t1=X[0x28af7];a=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x28af7]=t1;}
{int t1=X[0x28af4];y1=t1;}
{int t1=X[0x28af6];x1=t1;}
{int t1=X[0x28af5];y0=t1;}
{int t1=y1;{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x28af8];fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=X[0x28af9];x0=t1;}
{int t1=lim(a);X[0x28af8]=t1;}
{int t1=lim(a);a=((i64)x0<<32);y0=t1;}
{int t1=X[0x28aec];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}

{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0x28af9]=t1;}
{int t1=X[0x28adb];{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;x0=t1;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x28af4]=t1;}
{int t1=X[0x28af3];a=(i64)(t1)<<32;}
{{u64 q=((i64)167224<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{x0=2097152;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}

{int t1=lim(b);X[0x28af4]=t1;}
SPILL;return;
L28c90:;{int t1=X[0x28ae1];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{x0=128;}
{int t1=x0;X[0x28af5]=t1;}
{x0=1;}
{int t1=x0;X[0x28af2]=t1;}
{int t1=X[0x28aea];a=(i64)(t1)<<32;}
{int t1=X[0x28adc];y1=t1;}
{int t1=X[0x28afa];b=((i64)y1<<32);x1=t1;}
{int t1=y1;{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x28afa]=t1;}
{{i64 s=b;int n=12;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=12;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=x0;X[0x28af3]=t1;}
{int t1=lim(a);X[0x28aea]=t1;}
{int t1=X[0x28ae8];b=(i64)(t1)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fz<0)!=fv)goto L28c09;
if(fz==0)goto L28cb7;
{int t1=lim(b);X[0x28ae8]=t1;}
{int t1=X[0x28ae7];a=(i64)(t1)<<32;}
{SPILL;f_28c74_2(S);FILL;}
goto L28c09;
L28cb7:;{int t1=X[0x28ae9];a=(i64)(t1)<<32;}
{int t1=X[0x28aea];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L128;
{{i64 s=b;int n=5;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)23437<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=X[0x28ae7];a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){SPILL;f_28c70_2(S);FILL;}
goto L28c09;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28cc3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28cc3;
L128:;SPILL;return;
L28cc3:;{int t1=X[0x28ae1];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{a=0;fz=fe=0;fv=0;x0=-65536;}
{int t1=x0;X[0x28ae8]=t1;}
{int t1=x0;X[0x28ae9]=t1;}
{int t1=lim(a);X[0x28ae7]=t1;}
{SPILL;f_28d5d_1(S);FILL;}
goto L28d9d;
L28d9d:;{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{int t1=X[0x8ec],t2=Y[0x8ec];fz=fe=a;fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if(fz==0)goto L128;
{x0=-65536;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);Y[0x8ec]=t1;}
if((fz<0)!=fv)goto L128;
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=-131072;}
if(fz==0){b=((i64)x0<<32);}

{int t1=lim(a),t2=lim(b);fz=fe=b;fv=0;X[0x8ec]=t1;Y[0x8ec]=t2;}
if(fz==0)goto L128;
{int t1=X[0x8eb];y1=t1;}
{x0=1398102;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x1=15;}
{set0(a,0);}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{int t1=X[0x8ec],t2=Y[0x8ec];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz==0){a=b;}

{int t1=lim(a),t2=lim(b);X[0x8ec]=t1;Y[0x8ec]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28cd3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28cd3;
L128:;SPILL;return;
L28cd3:;{int t1=X[0x28ae1];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x28ae7];a=(i64)(t1)<<32;}
{x0=-65536;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=x0;X[0x28ae8]=t1;}
{int t1=x0;X[0x28ae9]=t1;}
{int t1=lim(a);X[0x28ae7]=t1;}
{SPILL;f_28d5d_1(S);FILL;}
goto L28d9d;
L28d9d:;{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{int t1=X[0x8ec],t2=Y[0x8ec];fz=fe=a;fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if(fz==0)goto L128;
{x0=-65536;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);Y[0x8ec]=t1;}
if((fz<0)!=fv)goto L128;
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=-131072;}
if(fz==0){b=((i64)x0<<32);}

{int t1=lim(a),t2=lim(b);fz=fe=b;fv=0;X[0x8ec]=t1;Y[0x8ec]=t2;}
if(fz==0)goto L128;
{int t1=X[0x8eb];y1=t1;}
{x0=1398102;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x1=15;}
{set0(a,0);}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{int t1=X[0x8ec],t2=Y[0x8ec];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz==0){a=b;}

{int t1=lim(a),t2=lim(b);X[0x8ec]=t1;Y[0x8ec]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ce6_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=0;}
{int t1=x0;X[0x28ae8]=t1;}
{x0=1048576;}
{int t1=x0;X[0x28af4]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ced_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=167154;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28cf2_2(State& S){
int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y0;X[0x28ae7]=t1;}
{x0=167161;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28cf9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28cf9;
L112:;{b=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(b);X[0x2c985]=t1;}
SPILL;return;
L28cf9:;{int t1=X[0x28ae7];a=((i64)y0<<32);x0=t1;}
{{i64 s=a;int n=9;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*128<<9),&a);fz=fe=a;}
{x0=6;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fc=(u64)a<256;fv=0;a-=256;fz=fe=a;}

{int t1=sx(a>>8);X[0x28ae7]=t1;}
goto L112;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28d38_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28d38;
L128:;SPILL;return;
L28c09:;{int t1=X[0x28af4];x0=t1;}
{int t1=X[0x28aeb];y1=t1;}
{int t1=X[0x28aea];a=((i64)y1<<32);y0=t1;}
{int t1=X[0x28ae6];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=X[0x28af2];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x1=t1;}
{int t1=X[0x28aec];{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{int t1=lim(b);X[0x28ae6]=t1;}
{int t1=y0;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x28aeb]=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=0;}
{int t1=x0;X[0x28aea]=t1;}
{int t1=lim(a);int t2=lim(a);x1=t1;X[0x28aec]=t2;}
{int t1=X[0x28ada];a=(i64)(t1)<<32;}
{{i64 s=a;int n=13;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y0<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y0<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=X[0x28ae6];b=(i64)(t1)<<32;}
{int t1=sx(a>>8);y1=t1;}
{int t1=sx(a>>8);a=((i64)y1*x1<<9);fv=0;fz=fe=a;X[0x28aed]=t1;}
{{i64 s=a;int n=13;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x28ae4]=t1;}
{int t1=sx(b>>8);X[0x28ae5]=t1;}
{int t1=X[0x28aeb];x0=t1;}
{int t1=X[0x28af7];a=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x28af7]=t1;}
{int t1=X[0x28af4];y1=t1;}
{int t1=X[0x28af6];x1=t1;}
{int t1=X[0x28af5];y0=t1;}
{int t1=y1;{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x28af8];fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=X[0x28af9];x0=t1;}
{int t1=lim(a);X[0x28af8]=t1;}
{int t1=lim(a);a=((i64)x0<<32);y0=t1;}
{int t1=X[0x28aec];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}

{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0x28af9]=t1;}
{int t1=X[0x28adb];{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;x0=t1;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=mag(((i64)y0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x28af4]=t1;}
{int t1=X[0x28af3];a=(i64)(t1)<<32;}
{{u64 q=((i64)167224<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{x0=2097152;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}

{int t1=lim(b);X[0x28af4]=t1;}
SPILL;return;
L28d38:;{x0=32;}
{int t1=x0;X[0x28af5]=t1;}
{x0=167224;}
{int t1=x0;X[0x28af3]=t1;}
{int t1=X[0x28aeb];y1=t1;}
{x0=2796202;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x28aea];x0=t1;}
{b=((i64)x0*699051<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=12;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x0=12;}
L28d4e:;{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28d4e;
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x0=t1;}
{int t1=y1;{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=lim(a);X[0x28af2]=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}

{int t1=lim(b);X[0x28aea]=t1;}
goto L28c09;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28d5d_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x28ae2];a=(i64)(t1)<<32;}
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
#define SPILL S.a=a;S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28d7f_1(State& S){
i64 a=S.a;i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_28d5d_1(S);FILL;}
{SPILL;f_28dd5_1(S);FILL;}
{SPILL;f_28d9d_1(S);FILL;}
{SPILL;f_28dea_1(S);FILL;}
{SPILL;f_28dc1_1(S);FILL;}
{SPILL;f_28afc_1(S);FILL;}
{int t1=X[0x28adc];a=(i64)(t1)<<32;}
{int t1=X[0x28add];b=(i64)(t1)<<32;}
{{const i64 h=a>>1&~255ll;fv=__builtin_add_overflow(h,b,&a);fc=(u64)a<(u64)h;}fz=fe=a;}
{{const i64 h=b>>1&~255ll;fv=__builtin_add_overflow(h,a,&b);fc=(u64)b<(u64)h;}fz=fe=b;}
{int t1=sx(a>>32);X[0x28adc]=t1;}
{int t1=sx(b>>32);X[0x28add]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28d7f_2(State& S){
i64 a=S.a;i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_28d5d_1(S);FILL;}
{SPILL;f_28dd5_1(S);FILL;}
{SPILL;f_28d9d_1(S);FILL;}
{SPILL;f_28dea_1(S);FILL;}
{SPILL;f_28dc1_1(S);FILL;}
{SPILL;f_28afc_2(S);FILL;}
{int t1=X[0x28adc];a=(i64)(t1)<<32;}
{int t1=X[0x28add];b=(i64)(t1)<<32;}
{{const i64 h=a>>1&~255ll;fv=__builtin_add_overflow(h,b,&a);fc=(u64)a<(u64)h;}fz=fe=a;}
{{const i64 h=b>>1&~255ll;fv=__builtin_add_overflow(h,a,&b);fc=(u64)b<(u64)h;}fz=fe=b;}
{int t1=sx(a>>32);X[0x28adc]=t1;}
{int t1=sx(b>>32);X[0x28add]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28d9d_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28d9d;
L128:;SPILL;return;
L28d9d:;{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{int t1=X[0x8ec],t2=Y[0x8ec];fz=fe=a;fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if(fz==0)goto L128;
{x0=-65536;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);Y[0x8ec]=t1;}
if((fz<0)!=fv)goto L128;
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=-131072;}
if(fz==0){b=((i64)x0<<32);}

{int t1=lim(a),t2=lim(b);fz=fe=b;fv=0;X[0x8ec]=t1;Y[0x8ec]=t2;}
if(fz==0)goto L128;
{int t1=X[0x8eb];y1=t1;}
{x0=1398102;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x1=15;}
{set0(a,0);}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{int t1=X[0x8ec],t2=Y[0x8ec];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz==0){a=b;}

{int t1=lim(a),t2=lim(b);X[0x8ec]=t1;Y[0x8ec]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28dc1_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28dc1;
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
L28dc1:;{int t1=X[0x28ae1];a=(i64)(t1)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=X[0x8e9];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{a=0;fz=fe=0;fv=0;}
{int t1=Y[0x8eb];set0(a,t1);}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set0(a,0);}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{y0=-524288;}
goto L280f9;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28dd5_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x28ae2];a=(i64)(t1)<<32;}
{int t1=X[0x28ae3];set0(a,t1);}
{int t1=X[0x28dd4];b=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x28ada];{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv){b=a;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){b=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=x0;a=(i64)(t1)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);X[0x28dd4]=t1;}
{int t1=lim(a);X[0x8e9]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28dea_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28dea;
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
L28dea:;{int t1=X[0x28ae2];x1=t1;}
{x0=349526;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{x0=1048576;}
{int t1=sx(a>>8);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2cb7d];b=(i64)(t1)<<32;}
{int t1=lim(a);{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2cb7d]=t1;}
if(fz==0)goto L128;
{a=(i64)(65536)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y0=-720896;}
{int t1=lim(a);y1=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=y1;y0=t1;}
goto L280f9;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28e24_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28e24;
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
L28e24:;{int t1=X[0x28ae8];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
{int t1=X[0x28aec];a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(183059)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{SPILL;f_285f4_2(S);FILL;}
{int t1=X[0x28ae8];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
{int t1=X[0x28aec];a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(183059)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
goto L28604;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28e4b_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);X[0x28ae1]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28e4f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28e4f;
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
L28e4f:;{S.ret=0x28e50;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L28b66;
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
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28e52_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(183298)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=183319;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28e60_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28e60;
L128:;SPILL;return;
L28e60:;{int t1=X[0x2cb80];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2cb80]=t1;}
{int t1=X[0x2cb7f];a=(i64)(t1)<<32;}
{int t1=X[0x2cb7e];x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L128;
{m0=(119)&0xffffff;}
{int t1=X[0x8eb],t2=Y[0x8eb];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28e7a;
{r0=modu(r0,-sx(1),0x77);}
{int t1=sx(r0);X[0x2cb7f]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
L28e7a:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);y1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);y0=t2;}
{int t1=sx(r0);X[0x2cb7f]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{S.ret=0x28e82;SPILL;f_28023_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L28e60;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28e60_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28e60;
L128:;SPILL;return;
L28e60:;{int t1=X[0x2cb80];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2cb80]=t1;}
{int t1=X[0x2cb7f];a=(i64)(t1)<<32;}
{int t1=X[0x2cb7e];x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L128;
{m0=(119)&0xffffff;}
{int t1=X[0x8eb],t2=Y[0x8eb];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28e7a;
{r0=modu(r0,-sx(1),0x77);}
{int t1=sx(r0);X[0x2cb7f]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
L28e7a:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);y1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x77);y0=t2;}
{int t1=sx(r0);X[0x2cb7f]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{S.ret=0x28e82;SPILL;f_28023_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L28e60;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28e88_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;const int ret=S.ret;
goto L28e88;
L128:;SPILL;return;
L129:;

S.skip=1;b=(i64)ret<<32;


SPILL;return;
L28e88:;{int t1=X[0x28ae1];a=(i64)(t1)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L128;
{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{int t1=lim(b);fz=fe=a;fv=0;x1=t1;}
if(fz==0)goto L128;
{int t1=X[0x8eb],t2=Y[0x8eb];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x28ae1];b=(i64)(t1)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L28ea4;
{b=((i64)x1<<32);x0=-1048576;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;x0=-7340032;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L28eac;
{b=((i64)y0<<32);}
{fz=fe=b;fv=0;}
if(fz==0)goto L28eac;
{int t1=X[0x8ea];a=(i64)(t1)<<32;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L28eac;
L28ea4:;{int t1=X[0x2cb80];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=131072;}
{int t1=x0;X[0x2cb80]=t1;}
{int t1=X[0x2cb81];x0=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
L28eac:;{x0=26;}
{int t1=lim(a);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2cb81]=t1;}
{SPILL;f_28eb8_2(S);FILL;}
{int t1=x1;a=(i64)(t1)<<32;}
{SPILL;f_28eb8_2(S);FILL;}
{int t1=y1;a=(i64)(t1)<<32;}
{SPILL;f_28eb8_2(S);FILL;}
{int t1=y0;a=(i64)(t1)<<32;}
{SPILL;f_28eb8_2(S);FILL;}
goto L129;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28eb8_2(State& S){
i64 a=S.a;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cb7e];r0=(t1)&0xffffff;}
{m0=(119)&0xffffff;}



{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x77);X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2cb7e]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ec3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc290cf=0;int lc29172=0;int lc29181=0;
goto L28ec3;
L128:;SPILL;return;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ee5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L28ee5;
L128:;SPILL;return;
L28ee5:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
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
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28eeb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
goto L28eeb;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ef0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
goto L28ef0;
L128:;SPILL;return;
L28ef0:;{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ef6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
goto L28ef6;
L128:;SPILL;return;
L28ef6:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28efb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
goto L28efb;
L128:;SPILL;return;
L28efb:;{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f01_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
goto L28f01;
L128:;SPILL;return;
L28f01:;{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f3a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
{SPILL;f_28f68_1(S);FILL;}
{x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_282ad(S);FILL;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_284af_1(S);FILL;}
goto L29161;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f3a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
{SPILL;f_28f68_1(S);FILL;}
{x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_282ad(S);FILL;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_284af_2(S);FILL;}
goto L29161;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f45_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
{SPILL;f_28f68_1(S);FILL;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f45_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
{SPILL;f_28f68_1(S);FILL;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f5a_2(State& S){
i64 a=S.a;i64 b=S.b;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;const int ret=S.ret;
goto L28f5a;
L128:;SPILL;return;
L129:;

S.skip=1;b=(i64)ret<<32;


SPILL;return;
L28f5a:;{u32 t1=r1;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L28f63;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L129;
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L129;
SPILL;return;
L28f63:;{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L128;
goto L129;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f68_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28f77=0;
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{y1=196608;}
{n2=(45)&0xffffff;}
L28f6b:;{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=45;}
x0=S.most;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{r2=(22)&0xffffff;}
{x1=8323072;}
{x0=8323072;}
{y0=-262144;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc28f77=lim(a)&0xffffff;if(!lc28f77)goto L28f89;
L28f79:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L28f7f;
lc28f77=1;
{int t1=sx(r2);r0=(t1)&0xffffff;}
goto L28f8e;
L28f7f:;{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}

{int v=sx(a>>32);fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_28fe4(S);FILL;}
if((fz<0)!=fv){SPILL;f_28fe9(S);FILL;}

{r2=(r2+n2)&0xffffff;} E28f77:if(--lc28f77>0)goto L28f79;
L28f89:;{int t1=x1;a=((i64)y1<<32);b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=131072;}
if(fz==0)goto L28f8e;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y1=0;}
if((fz<0)==fv)goto L28f6b;
L28f8e:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{int t1=X[0x2cc1b];x0=t1;}
{int t1=X[0x2cc1a];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)!=fv)goto L28f9f;
{{u64 q=((i64)22<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28f9f;
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=45;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28f9f;
{int t1=sx(r0);X[0x2cc1b]=t1;}
{int t1=lim(b);X[0x2cc1a]=t1;}
L28f9f:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=-131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=2289;}
if((fz<0)!=fv)goto L28fac;
{u32 t1=r2;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x1=2288;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r-0x3d)&0xffffff;}X[tox(t2)]=t1;}
L28fac:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L28fb8;
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
L28fb8:;{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{x0=131072;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2cc19];set0(a,t1);}
{a=(i64)((u64)a+256);fc=a==0;fv=a==INT64_MIN;fz=fe=a;}
{x0=168559;}
{int t1=sx(a>>8);u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>8);X[0x2cc19]=t1;}
{int t1=x0;X[0x2cc18]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=0;}
{int t1=lim(a);fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L28fd0;
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
L28fd0:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2836b_1(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28fd5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=65536;}
{int t1=x0;X[0x2cc1c]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{a=((i64)y0<<32);}
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
goto L2c2d1;
L2c2d1:;{int t1=sx(r1);X[0x1]=t1;}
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
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r2=r2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r2=S.r2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28fe4(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28fe4;
L128:;SPILL;return;
L28fe4:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=lim(a);x0=t1;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r2=r2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r2=S.r2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28fe9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r2=S.r2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(b);x1=t1;}
{int t1=lim(a);x0=t1;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28fed_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;
goto L28fed;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ff4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L28ff4;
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
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29004_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L29004;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29009_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L29009;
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
L29009:;{int t1=lim(a);X[0x2cc21]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2905f_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc1f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0){a=((i64)y0<<32);}

{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=65536;}
{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{{u64 q=((i64)256<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(b);X[0x2cc1c]=t1;}
{int t1=X[0x2cc19];set0(a,t1);}
{a=(i64)((u64)a+256);fc=a==0;fv=a==INT64_MIN;fz=fe=a;}

{int t1=sx(a>>8);u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>8);X[0x2cc19]=t1;}
{a=((i64)y0<<32);}
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);y0=t1;}
goto L2c2d1;
L2c2d1:;{int t1=sx(r1);X[0x1]=t1;}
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
{SPILL;f_285_1(S);FILL;}
{int t1=lim(a);Y[0xa]=t1;}
{n0=(16)&0xffffff;}
{SPILL;f_28c_1(S);FILL;}
{int t1=lim(a);Y[0xb]=t1;}
{n0=(19)&0xffffff;}
{SPILL;f_2a2_1(S);FILL;}
{int t1=lim(a);Y[0xc]=t1;}
{x0=0;}
{int t1=x0;Y[0x8]=t1;}
{int t1=x0;Y[0x9]=t1;}
{SPILL;f_e2e_1(S);FILL;}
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
{SPILL;f_2975e_1(S);FILL;}
{SPILL;f_29766_1(S);FILL;}
{SPILL;f_2b02f_1(S);FILL;}
{SPILL;f_2ae95_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2905f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc1f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0){a=((i64)y0<<32);}

{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=65536;}
{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{{u64 q=((i64)256<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(b);X[0x2cc1c]=t1;}
{int t1=X[0x2cc19];set0(a,t1);}
{a=(i64)((u64)a+256);fc=a==0;fv=a==INT64_MIN;fz=fe=a;}

{int t1=sx(a>>8);u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>8);X[0x2cc19]=t1;}
{a=((i64)y0<<32);}
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);y0=t1;}
goto L2c2d1;
L2c2d1:;{int t1=sx(r1);X[0x1]=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290ac_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc290cf=0;int lc29172=0;int lc29181=0;
goto L290ac;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290bb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc290cf=0;int lc29172=0;int lc29181=0;
goto L290bb;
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
L290bb:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290c0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc290cf=0;
{int t1=X[0x2ce5f];a=(i64)(t1)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290c5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc290cf=0;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290ee_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29108=0;
goto L290ee;
L128:;SPILL;return;
L290ee:;{set1(a,(int)(a>>32)&(262144));fz=sx(a>>32);fv=0;}

{S.ret=0x290f2;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L290fc;
SPILL;return;
L290fc:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2b9ee;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[tox(t2)]=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290f0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29108=0;
goto L290f0;
L128:;SPILL;return;
L290f0:;
{S.ret=0x290f2;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L290fc;
SPILL;return;
L290fc:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2b9ee;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[tox(t2)]=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290f6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29108=0;
goto L290f6;
L128:;SPILL;return;
L290f6:;
{S.ret=0x290f8;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3c)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=b;fv=0;X[0x2c98d]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2b9ee;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[tox(t2)]=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29101_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29108=0;
goto L29101;
L128:;SPILL;return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29113_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29119=0;int lc29144=0;
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];b=(i64)(t1)<<32;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;x0=t1;}
lc29119=lim(b)&0xffffff;if(!lc29119)goto L29122;
L2911b:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29121;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
L29121:;{r0=(r0+n0)&0xffffff;} E29119:if(--lc29119>0)goto L2911b;
L29122:;{fz=fe=a;fv=0;x0=8323072;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[tox(t2)]=t1;}
if(fz==0)goto L2913e;
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
SPILL;return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29127_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29144=0;int lc291e1=0;
goto L29127;
L128:;SPILL;return;
L29127:;
{S.ret=0x29129;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=131072;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2c98d]=t1;}
if(fz==0)goto L128;
{SPILL;f_2bb48_2(S);FILL;}
{SPILL;f_2a1b0_2(S);FILL;}
{a=((i64)y0<<32);}
{fz=fe=a;fv=0;x0=5570560;}
if(fz==0)goto L2913e;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L291d2;
SPILL;return;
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
L291d2:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ed2b]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=sx(r1);x1=t1;}
{int t1=X[0x2cc1a];x0=t1;}
lc291e1=x0&0xffffff;if(!lc291e1)goto L291ed;
L291e3:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-196608;}
if(fz!=0)goto L291ec;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L291ec;
lc291e1=1;
{SPILL;f_29250_2(S);FILL;}
goto L291d2;
L291ec:;{r0=(r0+n0)&0xffffff;} E291e1:if(--lc291e1>0)goto L291e3;
L291ed:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2913e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29144=0;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29150_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29155=0;
{r0=(22)&0xffffff;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29161_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29181=0;int lc29172=0;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_291b9_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc291be=0;
L291b9:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=sx(r1);x1=t1;}
{int t1=X[0x2cc1a];x0=t1;}
lc291be=x0&0xffffff;if(!lc291be)goto L291d1;
L291c0:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-131072;}
if(fz!=0)goto L291d0;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L291d0;
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L291d0;
lc291be=1;
{a=0;fz=fe=0;fv=0;x0=-131072;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
goto L291b9;
L291d0:;{r0=(r0+n0)&0xffffff;} E291be:if(--lc291be>0)goto L291c0;
L291d1:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_291d2_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc291e1=0;
L291d2:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ed2b]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=sx(r1);x1=t1;}
{int t1=X[0x2cc1a];x0=t1;}
lc291e1=x0&0xffffff;if(!lc291e1)goto L291ed;
L291e3:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-196608;}
if(fz!=0)goto L291ec;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L291ec;
lc291e1=1;
{SPILL;f_29250_1(S);FILL;}
goto L291d2;
L291ec:;{r0=(r0+n0)&0xffffff;} E291e1:if(--lc291e1>0)goto L291e3;
L291ed:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_291d2_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc291e1=0;
L291d2:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ed2b]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=sx(r1);x1=t1;}
{int t1=X[0x2cc1a];x0=t1;}
lc291e1=x0&0xffffff;if(!lc291e1)goto L291ed;
L291e3:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-196608;}
if(fz!=0)goto L291ec;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L291ec;
lc291e1=1;
{SPILL;f_29250_2(S);FILL;}
goto L291d2;
L291ec:;{r0=(r0+n0)&0xffffff;} E291e1:if(--lc291e1>0)goto L291e3;
L291ed:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_291ee_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc291fc=0;
L291ee:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ed2b]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];x0=t1;}
lc291fc=x0&0xffffff;if(!lc291fc)goto L29206;
L291fe:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L29205;
lc291fc=1;
{SPILL;f_29250_1(S);FILL;}
goto L291ee;
L29205:;{r0=(r0+n0)&0xffffff;} E291fc:if(--lc291fc>0)goto L291fe;
L29206:;{SPILL;f_2bb51(S);FILL;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_291ee_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc291fc=0;
L291ee:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ed2b]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];x0=t1;}
lc291fc=x0&0xffffff;if(!lc291fc)goto L29206;
L291fe:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L29205;
lc291fc=1;
{SPILL;f_29250_2(S);FILL;}
goto L291ee;
L29205:;{r0=(r0+n0)&0xffffff;} E291fc:if(--lc291fc>0)goto L291fe;
L29206:;{SPILL;f_2bb51(S);FILL;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2920a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2920a;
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
void f_2920a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2920a;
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
void f_29250_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L29250;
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
void f_29250_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L29250;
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
void f_29259_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L29259;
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
L29259:;{x0=-196608;}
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
#define SPILL S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29269_1(State& S){
u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cc18];r2=(t1)&0xffffff;}



SPILL;S.call(r2,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29269_2(State& S){
u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cc18];r2=(t1)&0xffffff;}



SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2926f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2927e=0;int lc292a5=0;int lc292cb=0;int lc292ef=0;
L2926f:;{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{x0=682;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2929f;
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{b=0;fz=fe=0;fv=0;y1=2288;}
{y0=2289;}
{x1=131072;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc2927e=lim(a)&0xffffff;if(!lc2927e)goto L2929a;
L29280:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29299;
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y1<<32);}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29299;
{int t1=sx(r5);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L29292;
{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29299;
L29292:;lc2927e=1;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{SPILL;f_28fd5_2(S);FILL;}
goto L2926f;
L29299:;{r0=(r0+n0)&0xffffff;} E2927e:if(--lc2927e>0)goto L29280;
L2929a:;{fz=fe=b;fv=0;x0=168607;}
if(fz!=0)goto L2929f;
{int t1=x0;X[0x2cc18]=t1;}
L2929f:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{y1=-65536;}
{y0=-131072;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc292a5=lim(a)&0xffffff;if(!lc292a5)goto L292b5;
L292a7:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L292b4;
lc292a5=1;
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{SPILL;f_2834e(S);FILL;}
{SPILL;f_2c312_2(S);FILL;}
goto L2929f;
L292b4:;{r0=(r0+n0)&0xffffff;} E292a5:if(--lc292a5>0)goto L292a7;
L292b5:;{int t1=X[0x2cc20];r0=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=-65536;}
if(fz==0)goto L292c4;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2cc20]=t1;}
if((fz<0)!=fv)goto L292c4;
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L292c4;
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
L292c4:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{x1=-262144;}
{y1=256;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc292cb=lim(a)&0xffffff;if(!lc292cb)goto L292e9;
L292cd:;{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L292e8;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=131072;}
if(fz==0)goto L292e8;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-131072;}
if(fz==0)goto L292e8;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L292e5;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int t1=sx(r1);b=(i64)(t1)<<32;}
{{u64 q=((i64)-56<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L292e8;
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L292e8;
L292e5:;lc292cb=1;
{SPILL;f_292f8_2(S);FILL;}
goto L292c4;
L292e8:;{r0=(r0+n0)&0xffffff;} E292cb:if(--lc292cb>0)goto L292cd;
L292e9:;{r0=(23)&0xffffff;}
{a=0;fz=fe=0;fv=0;n0=(45)&0xffffff;}
{x0=1;}
{int t1=X[0x2cc1a];x1=t1;}
lc292ef=x1&0xffffff;if(!lc292ef)goto L292f4;
L292f1:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;} E292ef:if(--lc292ef>0)goto L292f1;
L292f4:;
{int t1=lim(a);X[0x2caf1]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2929f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc292a5=0;int lc292cb=0;int lc292ef=0;
L2929f:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{y1=-65536;}
{y0=-131072;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc292a5=lim(a)&0xffffff;if(!lc292a5)goto L292b5;
L292a7:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L292b4;
lc292a5=1;
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{SPILL;f_2834e(S);FILL;}
{SPILL;f_2c312_2(S);FILL;}
goto L2929f;
L292b4:;{r0=(r0+n0)&0xffffff;} E292a5:if(--lc292a5>0)goto L292a7;
L292b5:;{int t1=X[0x2cc20];r0=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=-65536;}
if(fz==0)goto L292c4;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2cc20]=t1;}
if((fz<0)!=fv)goto L292c4;
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L292c4;
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
L292c4:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{x1=-262144;}
{y1=256;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc292cb=lim(a)&0xffffff;if(!lc292cb)goto L292e9;
L292cd:;{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L292e8;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=131072;}
if(fz==0)goto L292e8;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-131072;}
if(fz==0)goto L292e8;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L292e5;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int t1=sx(r1);b=(i64)(t1)<<32;}
{{u64 q=((i64)-56<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L292e8;
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L292e8;
L292e5:;lc292cb=1;
{SPILL;f_292f8_2(S);FILL;}
goto L292c4;
L292e8:;{r0=(r0+n0)&0xffffff;} E292cb:if(--lc292cb>0)goto L292cd;
L292e9:;{r0=(23)&0xffffff;}
{a=0;fz=fe=0;fv=0;n0=(45)&0xffffff;}
{x0=1;}
{int t1=X[0x2cc1a];x1=t1;}
lc292ef=x1&0xffffff;if(!lc292ef)goto L292f4;
L292f1:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;} E292ef:if(--lc292ef>0)goto L292f1;
L292f4:;
{int t1=lim(a);X[0x2caf1]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_292f8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L292f8;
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
L292f8:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(b);r2=(t1)&0xffffff;}
if(fz==0)goto L29303;
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
L29303:;{SPILL;f_29317_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{y0=-196608;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-262144;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L128;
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
void f_29313_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L29313;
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
L29313:;{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L28490;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.n2=n2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;n2=S.n2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29317_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 n2=S.n2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29317;
L128:;SPILL;return;
L29317:;{int t1=X[0x2cc1b];r2=(t1)&0xffffff;}
{n2=(45)&0xffffff;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{int t1=X[0x2cc1a];b=(i64)(t1)<<32;}
{int t1=sx(r2);y0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=1;}
if(fz!=0)goto L128;
{x1=-262144;}
L29322:;{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L29329;
{r2=(r2-n2)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29322;
L29329:;{int t1=sx(r2);X[0x2cc1b]=t1;}
{int t1=lim(b);X[0x2cc1a]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2932e_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{x0=983040;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29335_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29108=0;
goto L29335;
L128:;SPILL;return;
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
L29335:;
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3d)&0xffffff;}X[toy(t2)]=t1;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=327680;}
if(fz==0)goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29344;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L29348;
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
goto L2bb48;
L29344:;{SPILL;f_29101_2(S);FILL;}
goto L2bb48;
L29348:;{a=0;fz=fe=0;fv=0;}
goto L29101;
L2bb48:;{int t1=sx(r1);a=(i64)(t1)<<32;}
{{u64 q=((i64)94<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2934b_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x2934d;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2bf3e_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3b)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29351_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x29353;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2bf40_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3b)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29357_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{set1(a,(int)(a>>32)&(2097152));fz=sx(a>>32);fv=0;}

{S.ret=0x2935b;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3c)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29359_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x2935b;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3c)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2935d(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=168607;}
{int t1=x0;X[0x2cc18]=t1;}
{x0=-65536;}
{int t1=x0;X[0x17]=t1;}
{int t1=x0;Y[0x17]=t1;}
{x0=-262144;}
{int t1=x0;Y[0x19]=t1;}
{x0=22;}
{int t1=x0;X[0x2cc1b]=t1;}
{x0=1;}
{int t1=x0;X[0x2cc1a]=t1;}
{x0=0;}
{int t1=x0;X[0x1b]=t1;}
{int t1=x0;X[0x1c]=t1;}
{int t1=x0;X[0x802]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29374_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc293a3=0;int lc2937f=0;
goto L29374;
L128:;SPILL;return;
L29374:;{u32 t1=r1;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;r2=(242048)&0xffffff;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=4194304;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if(fz!=0)goto L2938c;
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
lc2937f=128;if(!lc2937f)goto L29385;
L29381:;{int t1=X[aty(r6)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];r2=modu(r2,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;set1(a,(s<<1)|fc);fc=s>>23;}fz=sx(a>>32);fv=0;X[tox(r2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} E2937f:if(--lc2937f>0)goto L29381;
L29385:;{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}

{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v^0x200));}

{int t1=sx(a>>32);u32 t2=r2;r2=modu(r2,-sx(1),0x7f);X[tox(t2)]=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
SPILL;return;
L2938c:;{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
{int t1=X[0x2cac4];x0=t1;}
{int t1=x0;X[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)3266<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
if(fz!=0){SPILL;f_293bb_1(S);FILL;}
{int t1=X[0xd];x0=t1;}
{int t1=x0;X[0x2cac4]=t1;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{r6=(2816)&0xffffff;}
{r2=(242048)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
lc293a3=64;if(!lc293a3)goto L293aa;
L293a5:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=modu(r6,sx(1),0x7f);x1=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=modu(r6,-sx(1),0x7f);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;int t3=lim(b);u32 t4=r6;r2=(r2+1)&0xffffff;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;X[toy(t4)]=t3;} E293a3:if(--lc293a3>0)goto L293a5;
L293aa:;{r6=(2816)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29374_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc293a3=0;int lc2937f=0;
goto L29374;
L128:;SPILL;return;
L29374:;{u32 t1=r1;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;r2=(242048)&0xffffff;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=4194304;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if(fz!=0)goto L2938c;
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
lc2937f=128;if(!lc2937f)goto L29385;
L29381:;{int t1=X[aty(r6)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;set1(a,(s<<1)|fc);fc=s>>23;}fz=sx(a>>32);fv=0;X[tox(r2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2937f:if(--lc2937f>0)goto L29381;
L29385:;{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}

{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v^0x200));}

{int t1=sx(a>>32);u32 t2=r2;r2=agu(r2,-sx(1),m2);X[tox(t2)]=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
SPILL;return;
L2938c:;{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
{int t1=X[0x2cac4];x0=t1;}
{int t1=x0;X[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)3266<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
if(fz!=0){SPILL;f_293bb_2(S);FILL;}
{int t1=X[0xd];x0=t1;}
{int t1=x0;X[0x2cac4]=t1;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{r6=(2816)&0xffffff;}
{r2=(242048)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
lc293a3=64;if(!lc293a3)goto L293aa;
L293a5:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=agu(r6,sx(1),m6);x1=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;int t3=lim(b);u32 t4=r6;r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;X[toy(t4)]=t3;} E293a3:if(--lc293a3>0)goto L293a5;
L293aa:;{r6=(2816)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29378_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc293a3=0;int lc2937f=0;
{u32 t1=r4;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=4194304;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if(fz!=0)goto L2938c;
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
lc2937f=128;if(!lc2937f)goto L29385;
L29381:;{int t1=X[aty(r6)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];r2=modu(r2,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;set1(a,(s<<1)|fc);fc=s>>23;}fz=sx(a>>32);fv=0;X[tox(r2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} E2937f:if(--lc2937f>0)goto L29381;
L29385:;{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}

{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v^0x200));}

{int t1=sx(a>>32);u32 t2=r2;r2=modu(r2,-sx(1),0x7f);X[tox(t2)]=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
SPILL;return;
L2938c:;{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
{int t1=X[0x2cac4];x0=t1;}
{int t1=x0;X[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)3266<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
if(fz!=0){SPILL;f_293bb_1(S);FILL;}
{int t1=X[0xd];x0=t1;}
{int t1=x0;X[0x2cac4]=t1;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{r6=(2816)&0xffffff;}
{r2=(242048)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
lc293a3=64;if(!lc293a3)goto L293aa;
L293a5:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=modu(r6,sx(1),0x7f);x1=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=modu(r6,-sx(1),0x7f);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;int t3=lim(b);u32 t4=r6;r2=(r2+1)&0xffffff;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;X[toy(t4)]=t3;} E293a3:if(--lc293a3>0)goto L293a5;
L293aa:;{r6=(2816)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29378_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc293a3=0;int lc2937f=0;
{u32 t1=r4;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=4194304;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if(fz!=0)goto L2938c;
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
lc2937f=128;if(!lc2937f)goto L29385;
L29381:;{int t1=X[aty(r6)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;set1(a,(s<<1)|fc);fc=s>>23;}fz=sx(a>>32);fv=0;X[tox(r2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2937f:if(--lc2937f>0)goto L29381;
L29385:;{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}

{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v^0x200));}

{int t1=sx(a>>32);u32 t2=r2;r2=agu(r2,-sx(1),m2);X[tox(t2)]=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
SPILL;return;
L2938c:;{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
{int t1=X[0x2cac4];x0=t1;}
{int t1=x0;X[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)3266<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r6=r2;}
if(fz!=0){SPILL;f_293bb_2(S);FILL;}
{int t1=X[0xd];x0=t1;}
{int t1=x0;X[0x2cac4]=t1;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{r6=(2816)&0xffffff;}
{r2=(242048)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
lc293a3=64;if(!lc293a3)goto L293aa;
L293a5:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=agu(r6,sx(1),m6);x1=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;int t3=lim(b);u32 t4=r6;r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;X[toy(t4)]=t3;} E293a3:if(--lc293a3>0)goto L293a5;
L293aa:;{r6=(2816)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.r2=r2;S.r4=r4;S.r6=r6;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;r2=S.r2;r4=S.r4;r6=S.r6;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_293ad_1(State& S){
int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cac4];x0=t1;}
{int t1=x0;X[0xd]=t1;}
{r6=(242048)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_293bb_1(S);FILL;}
{int t1=X[0xd];x0=t1;}
{int t1=x0;X[0x2cac4]=t1;}
{r6=(2816)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.r2=r2;S.r4=r4;S.r6=r6;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;r2=S.r2;r4=S.r4;r6=S.r6;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_293ad_2(State& S){
int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cac4];x0=t1;}
{int t1=x0;X[0xd]=t1;}
{r6=(242048)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_293bb_2(S);FILL;}
{int t1=X[0xd];x0=t1;}
{int t1=x0;X[0x2cac4]=t1;}
{r6=(2816)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_293bb_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc293bf=0;
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
lc293bf=128;if(!lc293bf)goto L293c4;
L293c1:;{u32 t1=r2;int t2=X[atx(t1)];r2=modu(r2,sx(1),0x7f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>32);u32 t2=r6;r6=modu(r6,sx(1),0x7f);{u32 s=(a>>32)&0xffffff;set1(a,(s<<1)|fc);fc=s>>23;}fz=sx(a>>32);fv=0;X[tox(t2)]=t1;} E293bf:if(--lc293bf>0)goto L293c1;
L293c4:;{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}

{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v^0x200));}

{int t1=sx(a>>32);u32 t2=r2;r2=modu(r2,-sx(1),0x7f);X[tox(t2)]=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{x0=64;}
{int t1=x0;X[0x2cac4]=t1;}
{x0=6291456;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=3145728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8323072;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz!=0&&(fz<0)==fv))goto L293e8;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);a=(i64)(183333)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);a=((i64)y0<<32);Y[0xd]=t1;}
{SPILL;f_29afa_1(S);FILL;}
{int t1=Y[0xd];{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);b=((i64)x1<<32);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b1a_1(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L293e8:;{SPILL;f_29afa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b38_1(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_293bb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc293bf=0;
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
lc293bf=128;if(!lc293bf)goto L293c4;
L293c1:;{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>32);u32 t2=r6;r6=agu(r6,sx(1),m6);{u32 s=(a>>32)&0xffffff;set1(a,(s<<1)|fc);fc=s>>23;}fz=sx(a>>32);fv=0;X[tox(t2)]=t1;} E293bf:if(--lc293bf>0)goto L293c1;
L293c4:;{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}

{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v^0x200));}

{int t1=sx(a>>32);u32 t2=r2;r2=agu(r2,-sx(1),m2);X[tox(t2)]=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{x0=64;}
{int t1=x0;X[0x2cac4]=t1;}
{x0=6291456;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=3145728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8323072;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz!=0&&(fz<0)==fv))goto L293e8;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);a=(i64)(183333)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);a=((i64)y0<<32);Y[0xd]=t1;}
{SPILL;f_29afa_1(S);FILL;}
{int t1=Y[0xd];{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);b=((i64)x1<<32);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b1a_2(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L293e8:;{SPILL;f_29afa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b38_2(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_293f1_1(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x3b180];a=(i64)(t1)<<32;}
{int t1=X[0x3b181];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=sx(a>>32);X[0x3b180]=t1;}
{int t1=sx(a>>32);X[0x2cc24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_293fc_1(State& S){
i64 a=S.a;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x3];r5=(t1)&0xffffff;}
{SPILL;f_1ad(S);FILL;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29400_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_2c6_1(S);FILL;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x39)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29405_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x39)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29407(State& S){
i64 a=S.a;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;r2=(242048)&0xffffff;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2940c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cac7];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;r2=(t1)&0xffffff;}
if(fz==0){SPILL;f_29430_1(S);FILL;}
{int t1=X[0x2cac1];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x32)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x31)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=a;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=X[atx(r0)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=X[aty(r0)];b=(i64)(t1)<<32;}
{int t1=lim(a);a=((i64)y0<<32);X[tox(r0)]=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y0<<32);}

{int t1=lim(b);X[toy(r0)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x31)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{y0=1048576;}
{int t1=lim(b);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.n2=n2;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;n2=S.n2;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29430_1(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29447=0;
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L29436;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L29436:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2943c;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2943c:;{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}
if(!fc)goto L29446;
{n2=(128)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){r2=r5;}



L29446:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
lc29447=16;if(!lc29447)goto L2945d;
L29449:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=a==INT64_MIN;a=mag(a);fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{int t1=X[atx(r0)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(b);X[tox(r0)]=t1;} E29447:if(--lc29447>0)goto L29449;
L2945d:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2945e_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2945e;
L128:;SPILL;return;
L2945e:;
{fz=fe=a;fv=0;x0=65536;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[toy(t2)]=t1;}
if(fz==0)goto L128;
{int t1=lim(a);a=(i64)(187610)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187618;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29474_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29474;
L128:;SPILL;return;
L29474:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=4096;}
if((fz<0)!=fv)goto L128;
{r2=(r2+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(r5);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;fz=fe=b;fv=0;X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=x0;X[tox(r2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29481_1(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29481;
L128:;SPILL;return;
L29481:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L128;
{r2=(r2+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{u32 t1=r1;{u32&r=t1;r=(r-0x32)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(r5);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2-1)&0xffffff;fz=fe=b;fv=0;X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=lim(a);X[tox(r2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2948d_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);a=(i64)(183338)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=X[0x2ca0a];int t2=lim(a);x0=t1;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x38)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29499_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{fz=fe=a;fv=0;x0=8388607;}
if(fz==0){a=((i64)x0<<32);}
if(fz==0)goto L294a6;
{SPILL;f_214_2(S);FILL;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{b=-((i64)y0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

L294a6:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x32)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2f0c5]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_294aa_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{SPILL;f_214_2(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x37)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2f0c5]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n5=n5;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n5=S.n5;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_294b2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L294b2;
L128:;SPILL;return;
L294b2:;{SPILL;f_2d2_2(S);FILL;}
{x0=256;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2f0c5]=t1;}
{r0=(22)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x37)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{int t1=sx(r1);y1=t1;}
goto L294d4;
L294d4:;{S.ret=0x294d5;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_294f5_2(S);FILL;}
{int t1=X[0x2caf2];b=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x2caf2]=t1;}
{n0=(45)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=sx(r2);a=((i64)y1<<32);x1=t1;}
L294e1:;{int t1=sx(r5);b=(i64)(t1)<<32;}
{{u64 q=((i64)2047<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r5;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L294f2;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=2292;}
if(fz==0)goto L294f1;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=2295;}
if((fz<0)!=fv)goto L294f2;
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L294f2;
L294f1:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
L294f2:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
goto L294e1;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_294bc_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=4194304;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2f0c5]=t1;}
if(fz==0)goto L294d2;
if((fz!=0&&(fz<0)==fv))goto L294ca;
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=256;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x36)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
goto L294d2;
L294ca:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x1=8323072;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x36)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

L294d2:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x36)&0xffffff;}X[tox(t2)]=t1;}
goto L294f5;
L294f5:;{S.ret=0x294f6;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;X[0x8f6]=t1;}
{b=(i64)(2048)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x8f6]=t1;}
{int t1=lim(b);X[0x8f4]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x37)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x8f4]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_294f5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{S.ret=0x294f6;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;X[0x8f6]=t1;}
{b=(i64)(2048)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x8f6]=t1;}
{int t1=lim(b);X[0x8f4]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x37)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x8f4]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29507_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{SPILL;f_214_2(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x34)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2f0c5]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2950f_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2950f;
L294aa:;
{SPILL;f_214_2(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x37)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2f0c5]=t1;}
SPILL;return;
L2950f:;
{SPILL;f_29526_2(S);FILL;}
goto L294aa;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n5=n5;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n5=S.n5;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29512_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29512;
L128:;SPILL;return;
L294d4:;{S.ret=0x294d5;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_294f5_2(S);FILL;}
{int t1=X[0x2caf2];b=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x2caf2]=t1;}
{n0=(45)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=sx(r2);a=((i64)y1<<32);x1=t1;}
L294e1:;{int t1=sx(r5);b=(i64)(t1)<<32;}
{{u64 q=((i64)2047<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r5;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L294f2;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=2292;}
if(fz==0)goto L294f1;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=2295;}
if((fz<0)!=fv)goto L294f2;
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L294f2;
L294f1:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
L294f2:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
goto L294e1;
L29512:;{fv=__builtin_add_overflow(a,((i64)y0*65536<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*512<<9),&a);fz=fe=a;}
{x0=256;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2f0c5]=t1;}
{int t1=sx(r1);y1=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x31)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_29526_2(S);FILL;}
{r0=(25)&0xffffff;}
{r5=(22)&0xffffff;}
goto L294d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2951e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2951e;
L294bc:;{x0=4194304;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2f0c5]=t1;}
if(fz==0)goto L294d2;
if((fz!=0&&(fz<0)==fv))goto L294ca;
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=256;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x36)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
goto L294d2;
L294ca:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x1=8323072;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x36)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

L294d2:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x36)&0xffffff;}X[tox(t2)]=t1;}
goto L294f5;
L294f5:;{S.ret=0x294f6;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;X[0x8f6]=t1;}
{b=(i64)(2048)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x8f6]=t1;}
{int t1=lim(b);X[0x8f4]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x37)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x8f4]=t1;}
SPILL;return;
L2951e:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x53)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_29526_2(S);FILL;}
goto L294bc;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29522_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29522;
L29507:;
{SPILL;f_214_2(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x34)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2f0c5]=t1;}
SPILL;return;
L29522:;{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x53)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_29526_2(S);FILL;}
goto L29507;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29526_2(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}r1=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x6)&0xffffff;}r4=((int)t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29529_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=4194304;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{r0=(r0+1)&0xffffff;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv)goto L29532;
if((fz!=0&&(fz<0)==fv))goto L29548;
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;b=(i64)(4194304)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
L29532:;{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=b;y1=t1;}
{SPILL;f_153_2(S);FILL;}
{int t1=lim(a);y0=t1;}
{b=((i64)y1*y0<<9);fv=0;fz=fe=b;}
{a=(i64)(183446)<<32;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{b=((i64)y1<<32);x0=-8388608;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{x0=4194304;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
SPILL;return;
L29548:;{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);y1=t1;}
{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29558_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=x1;X[toy(r5)]=t1;}
{a=b;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{r0=(r0+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
}
