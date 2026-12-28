typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{u64 p; u32 a,b;}S;
void sub_14072d3b0(S *x, S *y){ if(x!=y){ u64 p=x->p; u32 a=x->a, b=x->b; x->p=y->p; x->a=y->a; x->b=y->b; y->p=p; y->a=a; y->b=b; } }
