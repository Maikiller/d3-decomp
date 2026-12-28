typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{int id; u16 next; u8 pad[258];} E;
typedef struct{u8 a[0x100]; u32 cap; u8 b[4]; u16 high; u8 c[2]; u32 count; u8 d[2]; u16 freehead; u32 nfree; u8 e[8]; E*data;} Pool;
E*sub_1403c7c60(Pool*p,u16*i,E**pe){if(*i==0xffff){*i=0; *pe=p->data;} else {(*pe)++; (*i)++;}
 if(p->high!=0xffff){ while(*i<=p->high){ if((*pe)->id!=-1) return *pe; (*pe)++; (*i)++; } } return 0;}
