typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*next;}N;
#pragma code_seg(".aux")
static __forceinline int cnt(N*h,int*out){N*n;int i=0;for(n=h->next;n!=h;n=n->next)i++;*out=i;return 0;}
#pragma code_seg()
int sub_140ca5af0(u8*c,int*o){if(!o)return 0x1f;return cnt((N*)(c+0x180),o);}
int zz2(u8*c,int*o){if(!o)return 0x1f;return cnt((N*)(c+0x148),o);}
int zz3(u8*c,int*o){if(!o)return 0x1f;return cnt((N*)(c+0x280),o);}
int zz4(u8*c,int id,N**out){N*h,*n;if(!out)return 0x1f;h=(N*)(c+0x280);*out=0;for(n=h->next;n!=h;n=n->next)if(F(int,n,0xd0)==id){*out=n;return 0;}return 0x36;}
