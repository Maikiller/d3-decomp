typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
#include <string.h>
#include <stdlib.h>
typedef struct{int fam; u16 port; u16 p6; u32 addr; u16 w[8]; u32 scope;} A;
typedef struct{u16 fam,port; u32 a; u16 w[8]; u32 scope;} O;
void *sub_140c20eb0(A *s,O *o,u64 *len){
 u64 n=*len;
 switch(s->fam){
 case 3: *len=0x1c; if(n<0x1c) return 0;
  memset(o,0,28);
  o->fam=0x17; o->port=_byteswap_ushort(s->port); o->a=_byteswap_ulong(s->addr); o->scope=_byteswap_ulong(s->scope);
  o->w[0]=s->w[0]; o->w[1]=s->w[1]; o->w[2]=s->w[2]; o->w[3]=s->w[3]; o->w[4]=s->w[4]; o->w[5]=s->w[5]; o->w[6]=s->w[6]; o->w[7]=s->w[7]; break;
 case 2: *len=0x10; if(n<0x10) return 0;
  memset(o,0,16); o->fam=2; o->a=s->addr; o->port=_byteswap_ushort(s->port); break;
 }
 return o; }
