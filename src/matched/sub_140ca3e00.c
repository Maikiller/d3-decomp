typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*prev,*next;}N;
int sub_140ca3e00(void*a,u8*d){N*n=(N*)(d+0x238);n->next->prev=n->prev;n->prev->next=n->next;n->next=n;n->prev=n;return 0;}
