typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
u32 *sub_140189840(void*); void sub_1401754a0(char*,u64,u64); void sub_1408cdfd0(char*,u32);
void sub_140731540(void *a, u64 *b, void *c, char *d){
 u32 *r=sub_140189840(c); u32 n=r[1];
 if(n){ sub_1401754a0(d+r[0],*b,n); sub_1408cdfd0(d+r[0],r[1]); } }
