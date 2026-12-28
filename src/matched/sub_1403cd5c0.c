typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{int id; u16 next; u8 pad[810];} E;
typedef struct{u8 a[0x100]; u32 cap; u8 b[4]; u16 high; u8 c[2]; u32 count; u8 d[2]; u16 freehead; u32 nfree; u8 e[8]; E*data;} Pool;
void sub_1403cd5c0(Pool*p){u16 i; if(p){p->high=0xffff; p->count=0; p->freehead=0; p->nfree=p->cap;
 for(i=0;i<p->cap;){ E*e; e=&p->data[i]; i++; e->id=-1; e->next=i; }
 p->data[p->cap-1].next=0xffff;}}
