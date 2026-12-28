typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*next;void*p;u8*obj;}N;
u64 sub_140ca5c10(u8*c,int id){N*h,*n;h=(N*)(c+0x148);for(n=h->next;n!=h;n=n->next){u8*o=n->obj;if(F(int,o,0x14)==id)return F(u64,o,0x78);}h=(N*)(c+0x280);for(n=h->next;n!=h;n=n->next)if(F(int,n,0xd0)==id)return F(u64,n,0x120);h=(N*)(c+0x180);for(n=h->next;n!=h;n=n->next)if(F(int,n,0x88)==id)return F(u64,n,0xf8);return 0;}
