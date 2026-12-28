typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*next;}N;
int sub_140ca59a0(u8*c,int id,N**out){N*h,*n;if(!out)return 0x1f;h=(N*)(c+0x180);*out=0;for(n=h->next;n!=h;n=n->next)if(F(int,n,0x88)==id){*out=n;return 0;}return 0x36;}
