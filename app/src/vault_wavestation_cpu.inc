// SPDX-License-Identifier: GPL-3.0-or-later
// An HD641016 (Hitachi, 16 / 32 bits, sixteen banks of sixteen registers), as far as the Wavestation's program uses it. Written from
// the 1989 user's manual. Included by vault_wavestation_core.cpp, inside its namespace.
struct Cpu {
  Board*b; u32 gb[16][16]{},cb[16]{},pb[16]{}; u32 ssp=0,usp=0,pc=0; u8 gbn=0,bmr=0,vbn=0,cbn=0; u32 ebr=0,rbr=0,ibr=0,bsp=0; u16 sr=0x2700; bool asleep=false;  u32 ipc=0;
  bool X=0,N=0,Z=0,V=0,C=0; bool dead=false;
  u32&R(int n){return n==15?((sr&0x2000)?ssp:gb[gbn&15][15]):gb[gbn&15][n];}
  u16 getsr(){return u16((sr&0xff00)|X<<4|N<<3|Z<<2|V<<1|C);} void setsr(u16 v){sr=v&0xff00;X=v>>4&1;N=v>>3&1;Z=v>>2&1;V=v>>1&1;C=v&1;}
  u8 f8();u16 f16(); u32 f32(){u32 v=f16();return v<<16|f16();}
  static u32 mask(int s){return s==0?0xff:s==1?0xffff:0xffffffff;} static u32 msb(int s){return s==0?0x80:s==1?0x8000:0x80000000u;} static s32 sx(u32 v,int s){return s==0?s8(v):s==1?s16(v):s32(v);}
  u32 rd(u32 a,int s);
  void wr(u32 a,u32 v,int s);
  struct Ea{int k;u32 a;u32*r;}; // 0 register 1 memory 2 immediate
  s32 disp(int d){return d==0?0:d==1?s8(f8()):d==2?s16(f16()):s32(f32());}
  Ea ea(u8 e,int s,int bank=0){ e&=0x7f; auto reg=[&](int n)->u32&{return bank==1?cb[n]:bank==2?pb[n]:R(n);}; int n=e&15;
    if(e<0x40){s32 d=disp(e>>4);return{1,reg(n)+u32(d),nullptr};}
    if(e<0x50)return{0,0,&reg(n)};
    if(e<0x60){u32 a=reg(n);reg(n)+=(s==0&&n==15&&!bank)?2:1u<<s;return{1,a,nullptr};}
    if(e<0x70){reg(n)-=(s==0&&n==15&&!bank)?2:1u<<s;return{1,reg(n),nullptr};}
    switch(e){
     case 0x70:{u8 x=f8();return ea(x,s,1);} case 0x74:{u8 x=f8();return ea(x,s,2);}
     case 0x71:return{2,u32(s32(s8(f8()))),nullptr}; case 0x72:return{2,u32(s32(s16(f16()))),nullptr}; case 0x73:return{2,f32(),nullptr};
     case 0x75:return{1,u32(s32(s8(f8()))),nullptr}; case 0x76:return{1,u32(s32(s16(f16()))),nullptr}; case 0x77:return{1,f32(),nullptr};
     case 0x78:case 0x79:case 0x7a:case 0x7b:{u8 x=f8();s32 d=disp(e&3);return{1,(reg(x&15)<<(x>>4&3))+u32(d),nullptr};}
     case 0x7c:{u8 x=f8(),y=f8();s32 d=disp(x>>4&3);u32 i=R(y&15);if(!(x&0x40))i=u32(s32(s16(i)));return{1,reg(x&15)+(i<<(y>>4&3))+u32(d),nullptr};}
     case 0x7d:{u8 x=f8();if(x<0x80){u8 y=f8();s32 d=disp(x>>4&3);u32 i=reg(y&15);if(!(x&0x40))i=u32(s32(s16(i)));return{1,pc+(i<<(y>>4&3))+u32(d),nullptr};}
       s32 d=disp(x>>4&3);return{1,pc+u32(d),nullptr};}
     case 0x7e:{u8 x=f8();s32 d1=(x&0x20)?s32(f32()):s8(f8());s32 d2=(x&0x80)?s32(f32()):s8(f8());return{1,rd(reg(x&15)+u32(d1),2)+u32(d2),nullptr};}
    } dead=true;return{2,0,nullptr}; }
  u32 get(const Ea&e,int s){return e.k==0?(*e.r&mask(s)):e.k==2?(e.a&mask(s)):rd(e.a,s);}
  void put(const Ea&e,u32 v,int s){ if(e.k==0){u32 m=mask(s);*e.r=(*e.r&~m)|(v&m);} else if(e.k==1)wr(e.a,v,s); else dead=true; }
  void push32(u32 v){R(15)-=4;wr(R(15),v,2);} u32 pop32(){u32 v=rd(R(15),2);R(15)+=4;return v;} void push16(u16 v){R(15)-=2;wr(R(15),v,1);} u16 pop16(){u16 v=u16(rd(R(15),1));R(15)+=2;return v;}
  void nz(u32 v,int s){v&=mask(s);N=(v&msb(s))!=0;Z=v==0;} void lg(u32 v,int s){nz(v,s);V=C=0;}
  u32 add(u32 d,u32 q,int s,bool x=false,bool ext=false){u32 m=mask(s);d&=m;q&=m;u64 r=u64(d)+q+(x?1:0);u32 v=u32(r)&m;C=X=(r>>(8<<s))&1;V=((~(d^q)&(d^v))&msb(s))!=0;N=(v&msb(s))!=0;if(ext){if(v)Z=0;}else Z=v==0;return v;}
  u32 sub(u32 d,u32 q,int s,bool x=false,bool ext=false,bool cmp=false){u32 m=mask(s);d&=m;q&=m;u32 v=(d-q-(x?1:0))&m;bool c=u64(d)<u64(q)+(x?1:0);C=c;if(!cmp)X=c;V=(((d^q)&(d^v))&msb(s))!=0;N=(v&msb(s))!=0;if(ext){if(v)Z=0;}else Z=v==0;return v;}
  bool cc(int c){switch(c&15){case 0:return 1;case 1:return 0;case 2:return !C&&!Z;case 3:return C||Z;case 4:return !C;case 5:return C;case 6:return !Z;case 7:return Z;case 8:return !V;case 9:return V;case 10:return !N;case 11:return N;case 12:return N==V;case 13:return N!=V;case 14:return !Z&&N==V;default:return Z||N!=V;}}
  void exc(int v){u16 o=getsr();sr|=0x2000;push32(pc);push16(o);pc=rd(ebr+u32(v)*4,2)&0xffffff;}
  bool irq(int level,int v){ if(level<=((sr>>8)&7))return false; asleep=false; u16 o=getsr(); sr|=0x2000; push32(pc); push16(o); sr=u16((sr&~0x0700)|level<<8|0x1000); pc=rd(ebr+u32(v)*4,2)&0xffffff; return true; }
  void reset(){ssp=rd(0,2);pc=rd(4,2)&0xffffff;sr=0x2700;bmr=0;gbn=0;}
  void shift(int k,u32 cnt,const Ea&e,int s){u32 v=get(e,s),m=mask(s),h=msb(s);int w=8<<s;V=0;C=0;(void)w;
    for(u32 i=0;i<cnt;i++)switch(k){
      case 0:C=X=v&1;v=(v>>1)|(v&h);break; case 1:C=X=v&1;v>>=1;break; case 2:C=v&1;v=(v>>1)|(C?h:0);break; case 3:{bool o=X;C=X=v&1;v=(v>>1)|(o?h:0);break;}
      case 4:{bool o=(v&h)!=0;C=X=o;v=(v<<1)&m;if(((v&h)!=0)!=o)V=1;break;} case 5:C=X=(v&h)!=0;v=(v<<1)&m;break; case 6:C=(v&h)!=0;v=((v<<1)|C)&m;break; case 7:{bool o=X;C=X=(v&h)!=0;v=((v<<1)|o)&m;break;} }
    if(cnt==0&&(k==3||k==7))C=X; nz(v,s);put(e,v,s);}
  u32 crget(u8 c){switch(c){case 1:return vbn;case 0x20:return getsr()&0xff;case 0x40:return cbn;case 0x41:return bsp;case 0x80:return bmr;case 0x81:return gbn;case 0xa0:return getsr();case 0xc0:return ebr;case 0xc1:return rbr;case 0xc2:return gb[gbn&15][15];case 0xc3:return ibr;}dead=true;return 0;}
  void crset(u8 c,u32 v){switch(c){case 1:vbn=u8(v);return;case 0x20:setsr(u16((sr&0xff00)|(v&0xff)));return;case 0x40:cbn=u8(v);return;case 0x41:bsp=v;return;case 0x80:bmr=u8(v);return;case 0x81:gbn=u8(v);return;case 0xa0:setsr(u16(v));return;case 0xc0:ebr=v;return;case 0xc1:rbr=v;return;case 0xc2:gb[gbn&15][15]=v;return;case 0xc3:ibr=v;return;}dead=true;}
  static int crsz(u8 c){return c==1||c==0x80||c==0x81?0:c==0x20||c==0xa0?1:2;}
  void bank(u8 n,u16 list){u32 t[16];for(int i=0;i<16;i++)t[i]=gb[gbn&15][i];gbn=n;for(int i=0;i<16;i++)if(list>>i&1)gb[gbn&15][i]=t[i];}
  void step();
};
