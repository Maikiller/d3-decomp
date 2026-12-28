typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
u8 f(char*s,u64 off,s64 pos,u32 len,u64*po,u32*pl){s64 end=*(s64*)(s+0x60); if(pos<=end && pos+(s64)len>end){ if(pos<end){u32 k=(u32)end-(u32)pos; off+=k; len-=k;} *po=off; *pl=len; return 1;} return 0;}
