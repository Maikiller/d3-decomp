typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_140150c90(char*p){u32*d=(u32*)P(p,0); u64 n=(u64)((u32*)P(p,8)-d); u32 c=(u32)n-D(p,0x18);
 if(c){ u32 i=(u32)n; do{ i--; c--; if((u64)i<n && d[i]){ u32 m=0x80000000u; int b=32; do{ b--; if(m&d[i]) return (c<<5)+b; m>>=1;}while(b);} }while(c);} return 0;}
