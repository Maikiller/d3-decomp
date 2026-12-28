typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*next;}N;
int sub_140ca59e0(u8*c,int i,int*out){N*h,*n;if(out){h=(N*)(c+0x180);if(i>=0){n=h->next;if(n!=h){while(i>0){n=n->next;if(n==h)return 0x1f;i--;}if(n){*out=F(int,n,0x88);return 0;}}}}return 0x1f;}
