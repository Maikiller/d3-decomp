typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct N{int a,b; u8 pad[0xc]; u8 fl; u8 pad2[3]; struct N*next; u8 pad3[0x18]; u8 x;}N;
u8 sub_140c1ac00(u8*o){ N*n=*(N**)(o+0x300); if(n){ u8 f=n->x; signed char c=(signed char)((f==0xff)-1); do{ if(f!=0xff){ if((signed char)n->x-c>1) return 0; c=n->x; } else { if(n->a==-2){ n->a=c++; n->fl|=0x40; } if(n->b==-2){ n->b=c++; n->fl|=0x80; } { u8 t=(u8)c; c++; n->x=t; } } n=n->next; }while(n); } return 1; }
