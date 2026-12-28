typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*next;void*p;u8*obj;}N;
int sub_140ca5aa0(u8*c,int i,int*out){N*h,*n;u8*o;if(out){h=(N*)(c+0x148);if(i>=0){n=h->next;if(n!=h){while(i>0){n=n->next;if(n==h)goto z;i--;}goto g;}}z:n=0;g:o=n->obj;if(o){*out=F(int,o,0x14);return 0;}}return 0x1f;}
