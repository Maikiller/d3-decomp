typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*next;void*p;u8*obj;}N;
int sub_140ca5a30(u8*c,int id,u8**out){N*h,*n;if(!out)return 0x1f;h=(N*)(c+0x148);*out=0;for(n=h->next;n!=h;n=n->next){u8*o=n->obj;if(F(int,o,0x14)==id){*out=o;return 0;}}return 0x36;}
