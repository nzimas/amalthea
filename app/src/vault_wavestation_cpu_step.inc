// SPDX-License-Identifier: GPL-3.0-or-later
// One instruction. (Included as vault_wavestation_cpu.inc is.)
void Cpu::step(){ ipc=pc; u8 o=f8(); int s=o&3;
    auto pair=[&](int ss,int sd,Ea&a,Ea&d,u32&v){u8 e=f8();a=ea(e,ss);v=get(a,ss);u8 g=(e&0x80)?0x40:f8();d=ea(g,sd);};
    Ea a{},d{};u32 v=0;
    switch(o){
    case 0x00:case 0x01:case 0x02:pair(s,s,a,d,v);put(d,add(get(d,s),v,s),s);break;
    case 0x04:case 0x05:case 0x06:pair(s,s,a,d,v);put(d,sub(get(d,s),v,s),s);break;
    case 0x08:case 0x09:case 0x0a:pair(s,s,a,d,v);sub(get(d,s),v,s,0,0,1);break;
    case 0x0c:case 0x0d:case 0x0e:pair(s,s,a,d,v);lg(v,s);put(d,v,s);break;
    case 0x10:case 0x11:case 0x12:v=u32(s32(s8(f8())));d=ea(f8(),s);put(d,add(get(d,s),v,s),s);break;
    case 0x14:case 0x15:case 0x16:d=ea(f8(),s);lg(0,s);put(d,0,s);break;
    case 0x18:case 0x19:case 0x1a:v=u32(s32(s8(f8())));d=ea(f8(),s);sub(get(d,s),v,s,0,0,1);break;
    case 0x1c:case 0x1d:case 0x1e:v=u32(s32(s8(f8())));d=ea(f8(),s);lg(v,s);put(d,v,s);break;
    case 0x20:case 0x21:case 0x22:{u8 x=f8();d={0,0,&R(x&15)};put(d,add(R(x&15),R(x>>4),s),s);break;}
    case 0x24:case 0x25:case 0x26:{u8 x=f8();d={0,0,&R(x&15)};put(d,sub(R(x&15),R(x>>4),s),s);break;}
    case 0x28:case 0x29:case 0x2a:{u8 x=f8();sub(R(x&15),R(x>>4),s,0,0,1);break;}
    case 0x2c:case 0x2d:case 0x2e:{u8 x=f8();v=R(x>>4);lg(v,s);d={0,0,&R(x&15)};put(d,v,s);break;}
    case 0x30:case 0x31:case 0x32:{u8 x=f8();d={0,0,&R(x>>4)};put(d,add(R(x>>4),x&15,s),s);break;}
    case 0x34:case 0x35:case 0x36:{u8 x=f8();d={0,0,&R(x>>4)};put(d,sub(R(x>>4),x&15,s),s);break;}
    case 0x38:case 0x39:case 0x3a:case 0x3c:case 0x3d:case 0x3e:{u8 x=f8();v=u32((x&8)?s32(x&15)-16:s32(x&15));d={0,0,&R(x>>4)};if(o&4){lg(v,s);put(d,v,s);}else sub(R(x>>4),v,s,0,0,1);break;}
    case 0x40:case 0x41:case 0x42:pair(s,2,a,d,v);put(d,get(d,2)+u32(sx(v,s)),2);break;
    case 0x44:case 0x45:case 0x46:pair(s,2,a,d,v);put(d,get(d,2)-u32(sx(v,s)),2);break;
    case 0x48:case 0x49:case 0x4a:pair(s,2,a,d,v);sub(get(d,2),u32(sx(v,s)),2,0,0,1);break;
    case 0x4c:case 0x4d:case 0x4e:pair(s,2,a,d,v);v=u32(sx(v,s));put(d,v,2);break;
    case 0x50:case 0x51:case 0x52:pair(s,s,a,d,v);put(d,add(get(d,s),v,s,X,1),s);break;
    case 0x54:case 0x55:case 0x56:pair(s,s,a,d,v);put(d,sub(get(d,s),v,s,X,1),s);break;
    case 0x58:case 0x59:case 0x5a:d=ea(f8(),s);lg(get(d,s),s);break;
    case 0x5c:case 0x5d:case 0x5e:d=ea(f8(),s);v=R(0);lg(v,s);put(d,v,s);break;
    case 0x60:case 0x61:case 0x62:case 0x64:case 0x65:case 0x66:{u8 x=f8();u32 n=(o&4)?x&31:R(x&15)&255;d=ea(f8(),s);shift(x>>5,n,d,s);break;}
    case 0x68:case 0x69:case 0x6a:case 0x6c:case 0x6d:case 0x6e:{u8 x=f8();u32 n=((o&4)?x&31:R(x&15))&((8u<<s)-1);d=ea(f8(),s);v=get(d,s);Z=!(v>>n&1);int k=x>>5&3;if(k==0)put(d,v|1u<<n,s);else if(k==1)put(d,v^1u<<n,s);else if(k==2)put(d,v&~(1u<<n),s);break;}
    case 0x70:case 0x71:case 0x72:{u8 e=f8()&0x7f;if(e>=0x60&&e<0x70){u16 l=f16();u32 t[16];for(int i=0;i<16;i++)t[i]=R(i);u32 p=R(e&15);for(int i=15;i>=0;i--)if(l>>i&1){p-=1u<<s;wr(p,t[i],s);}R(e&15)=p;}
      else{bool inc=e>=0x50&&e<0x60;Ea m=inc?Ea{1,R(e&15),nullptr}:ea(e,s);u16 l=f16();u32 p=m.a;for(int i=0;i<16;i++)if(l>>i&1){wr(p,R(i),s);p+=1u<<s;}if(inc)R(e&15)=p;}break;}
    case 0x74:case 0x75:case 0x76:{u8 e=f8()&0x7f;bool inc=e>=0x50&&e<0x60,dec=e>=0x60&&e<0x70;if(dec){dead=true;break;}Ea m=inc?Ea{1,R(e&15),nullptr}:ea(e,s);u16 l=f16();u32 p=m.a;for(int i=0;i<16;i++)if(l>>i&1){u32 q=rd(p,s);u32&r=R(i);r=(r&~mask(s))|q;p+=1u<<s;}if(inc)R(e&15)=p;break;}
    case 0x80:case 0x81:case 0x82:pair(s,s,a,d,v);v&=get(d,s);lg(v,s);put(d,v,s);break;
    case 0x84:case 0x85:case 0x86:pair(s,s,a,d,v);v^=get(d,s);lg(v,s);put(d,v,s);break;
    case 0x88:case 0x89:case 0x8a:pair(s,s,a,d,v);v|=get(d,s);lg(v,s);put(d,v,s);break;
    case 0x8c:case 0x8d:case 0x8e:d=ea(f8(),s);put(d,sub(0,get(d,s),s),s);break;
    case 0x9c:case 0x9d:case 0x9e:d=ea(f8(),s);put(d,sub(0,get(d,s),s,X,1),s);break;
    case 0x90:case 0x91:case 0x92:d=ea(f8(),s);v=~get(d,s);lg(v,s);put(d,v,s);break;
    case 0x94:case 0x95:{u8 x=f8(),y=f8();int w=o&1;u32 inc=1u<<w;u32&cn=R(x&15);u16 n=u16(cn);bool bk=x&0x40;if(x&0x80){u8 z=f8();u16 keep=getsr();bool any=n>0,hit=false;while(n){n--;if(bk){R(y&15)-=inc;}u32 q;if((x&0x30)==0)q=R(y>>4);else{if(bk)R(y>>4)-=inc;q=rd(R(y>>4),w);if(!bk)R(y>>4)+=inc;}sub(rd(R(y&15),w),q,w,0,0,1);if(!bk)R(y&15)+=inc;if(cc(z&15)){hit=true;break;}}setsr(keep);if(any)Z=!hit;R(z>>4)=(R(z>>4)&0xffff0000u)|n;break;}
      while(n){n--;if(bk)R(y&15)-=inc;if((x&0x30)==0)wr(R(y&15),R(y>>4),w);else{if(bk)R(y>>4)-=inc;wr(R(y&15),rd(R(y>>4),w),w);if(!bk)R(y>>4)+=inc;}if(!bk)R(y&15)+=inc;}cn&=0xffff0000u;break;}
    case 0x98:case 0x99:case 0x9a:{s32 q=disp(s+1);pc+=u32(q);break;}
    case 0x9b:d=ea(f8(),2);pc=d.a&0xffffff;break;
    case 0xa0:case 0xa1:case 0xa2:{s32 q=disp(s+1);if(Z)pc+=u32(q);break;}
    case 0xb0:case 0xb1:case 0xb2:{s32 q=disp(s+1);if(!Z)pc+=u32(q);break;}
    case 0xa4:case 0xa5:case 0xa6:{u8 x=f8();s32 q=disp(s+1);if(cc(x))pc+=u32(q);break;}
    case 0xa8:case 0xa9:case 0xaa:{s32 q=disp(s+1);push32(pc);pc+=u32(q);break;}
    case 0xab:d=ea(f8(),2);push32(pc);pc=d.a&0xffffff;break;
    case 0xac:case 0xad:case 0xae:{u32&r=R(f8()&15);if(s==0){r=(r&0xffff0000u)|(r&0xff);lg(r,1);}else if(s==1){r&=0xffff;lg(r,2);}else{r&=0xff;lg(r,2);}break;}
    case 0xbc:case 0xbd:case 0xbe:{u32&r=R(f8()&15);if(s==0){r=(r&0xffff0000u)|u16(s16(s8(r)));lg(r,1);}else if(s==1){r=u32(s32(s16(r)));lg(r,2);}else{r=u32(s32(s8(r)));lg(r,2);}break;}
    case 0xb3:{u8 x=f8();u32 t=R(x>>4);R(x>>4)=R(x&15);R(x&15)=t;break;}
    case 0xb4:case 0xb5:case 0xb6:{u8 x=f8();s32 q=disp(s+1);if(!cc(x)){u32&r=R(x>>4);u16 n=u16(r-1);r=(r&0xffff0000u)|n;if(n!=0xffff)pc+=u32(q);}break;}
    case 0xb7:{u8 x=f8();d=ea(f8(),0);put(d,cc(x)?0xff:0,0);break;}
    case 0xb8:case 0xb9:case 0xba:{s32 q=disp(s+1);pc=pop32()&0xffffff;R(15)+=u32(q);break;}
    case 0xbb:pc=pop32()&0xffffff;break;
    case 0xbf:{u8 e=f8();a=ea(e,2);u8 g=(e&0x80)?0x40:f8();d=ea(g,2);put(d,a.a,2);break;}
    case 0xd0:case 0xd1:case 0xd2:{int n=f8()&15;s32 q=disp(s+1);push32(R(n));R(n)=R(15);R(15)+=u32(q);break;}
    case 0xd3:{int n=f8()&15;R(15)=R(n);R(n)=pop32();break;}
    case 0xd4:{u8 x=f8();pair(2,1,a,d,v);int p=int(R(x>>4)&31),n=int(R(x&15)&15);if(!n)n=16;u32 q=(v<<p)>>(32-n);lg(q,1);put(d,q,1);break;}
    case 0xd5:{u8 x=f8();pair(1,2,a,d,v);int p=int(R(x>>4)&31),n=int(R(x&15)&15);if(!n)n=16;u32 q=v&((1u<<n)-1);lg(q<<(16-n),1);int sh=32-p-n;u32 m=sh>=0?((1u<<n)-1)<<sh:((1u<<n)-1)>>-sh;u32 w=sh>=0?q<<sh:q>>-sh;put(d,(get(d,2)&~m)|(w&m),2);break;}
    case 0xe0:case 0xe1:{int z=o&1?2:1;pair(z,z,a,d,v);int n=1<<z;for(int i=n-1;i>=0;i--)wr(d.a+u32(i)*2,v>>(8*(n-1-i)),0);break;}
    case 0xe2:case 0xe3:{int z=o&1?2:1;u8 e=f8();a=ea(e,z);int n=1<<z;v=0;for(int i=0;i<n;i++)v=v<<8|rd(a.a+u32(i)*2,0);u8 g=(e&0x80)?0x40:f8();d=ea(g,z);put(d,v,z);break;}
    case 0xe4:case 0xe5:case 0xe6:case 0xe7:{u8 n=(o&2)?f8():u8(R(f8()&15));u16 l=(o&1)?f16():0;push16(u16(gbn<<8));bank(n,l);break;}
    case 0xe8:case 0xe9:{u16 l=(o&1)?f16():0;u8 n=u8(pop16()>>8);bank(n,l);break;}
    case 0xea:case 0xeb:{int z=(o&1)+1;d=ea(f8(),z);v=get(d,z);v=z==1?u32(u16(v<<8|v>>8)):(v<<16|v>>16);lg(v,z);put(d,v,z);break;}
    case 0xec:d=ea(f8(),0);v=get(d,0);lg(v,0);put(d,v|0x80,0);break;
    case 0xee:{u8 x=f8();int z=x>>4&1;pair(z,z+1,a,d,v);u32 q=get(d,z);u32 r=(x&0x40)?(q&mask(z))*(v&mask(z)):u32(sx(q,z)*sx(v,z));lg(r,z+1);put(d,r,z+1);break;}
    case 0xef:{u8 x=f8();int z=x>>4&1;pair(z,z+1,a,d,v);u32 q=get(d,z+1);int w=8<<z;C=0;if(!(v&mask(z))){N=0;Z=1;V=0;exc(5);break;}
      if(x&0x40){u32 k=v&mask(z);u64 r=u64(q)/k;if(r>mask(z)){V=1;break;}V=0;nz(u32(r),z);put(d,u32(r)|(q%k)<<w,z+1);}
      else{s64 y=sx(q,z+1),k=sx(v,z),r=y/k,m=y%k;if(r!=sx(u32(r),z)){V=1;break;}V=0;nz(u32(r),z);put(d,(u32(r)&mask(z))|(u32(m)&mask(z))<<w,z+1);}break;}
    case 0xf0:break; case 0xf1:{u16 q=pop16();pc=pop32()&0xffffff;setsr(q);break;}
    case 0xf2:exc(32+(f8()&15));break;
    case 0xf4:{pc=ipc+1;setsr(u16((sr&0xff00)|(pop16()&0xff)));pc=pop32()&0xffffff;break;}
    case 0xf5:asleep=true;break;
    case 0xf8:case 0xf9:case 0xfa:{u8 c=f8();int z=crsz(c);if(c==0x20)z=0;u8 e=f8();a=ea(e,z);v=get(a,z);u32 q=crget(c);crset(c,o==0xf8?q&v:o==0xf9?q|v:q^v);break;}
    case 0xfb:{u8 c=f8();int z=c==0x20?0:crsz(c);u8 e=f8();a=ea(e,z);crset(c,get(a,z));break;}
    case 0xfc:{u8 c=f8();int z=c==0x20?0:crsz(c);u8 e=f8();a=ea(e,z);put(a,crget(c),z);break;}
    case 0xff:break;
    default: dead=true; } }
