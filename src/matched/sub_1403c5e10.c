typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{int id; u16 next; u8 pad[166];} E;
typedef struct{u8 a[0x100]; u32 cap; u8 b[4]; u16 high; u8 c[2]; u32 count; u8 d[2]; u16 freehead; u32 nfree; u8 e[8]; E*data;} Pool;
void sub_1403c5e10(Pool*p,E*e){u16 i=(u16)e->id; if(e->id!=-1){ e->id=-1; e->next=p->freehead; p->nfree++; p->freehead=i;
 if(i==p->high){ do{ p->high--; e--; }while(p->high!=0xffff && e->id==-1); } p->count--; }}
