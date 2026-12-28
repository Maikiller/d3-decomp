typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u32 cp:24; u32 x:4; u32 len:2; u32 y:2;} B;
char sub_140c1b640(u8 c,B *s){
 switch(s->len){
 case 3: if(s->cp==0){ if(c<0x90) goto bad; } else if(s->cp==4){ if(c>=0x90) goto bad; } break;
 case 2: if(s->cp==0){ if(c<0xa0) goto bad; } else if(s->cp==0xd){ if(c>=0xa0) goto bad; } break;
 case 1: if(s->cp<2) goto bad; break;
 }
 return 1;
bad: s->len=0; return 0; }
