typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct{float f;int g;}P;
typedef struct N{struct N*next,*prev;P v;}N;
#pragma code_seg(".aux")
static __inline P get(N*n){return n->v;}
#pragma code_seg()
int sub_140ca2de0(u8*c){N*h=(N*)(c+0x230),*n=h->next;if(n!=h||h->prev!=h){float m=0;for(;n!=h;n=n->next)m=m>get(n).f?m:get(n).f;F(float,c,0x298)=m;}return 0;}
