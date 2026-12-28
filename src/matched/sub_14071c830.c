typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{u32 a,b;}P;
P *sub_14071c830(P *r, u32 **cur, u32 *left, u32 *ok){ u32 *s; if(*left<8){ *ok=0; *(u64*)r=~0ULL; return r; } *ok=1; *left-=8; s=*cur; { u32 a=s[0], b=s[1]; *cur=s+2; r->a=a; r->b=b; } return r; }
