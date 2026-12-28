typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
char *sub_14017dce0(void*); __declspec(dllimport) int imp_f(char*);
int sub_1406f92a0(void *a, char *b, void *c, u32 *out){
 char *x=P(b,0x20); int v=imp_f(sub_14017dce0(c)); u32 m=*out; int n=D(x,0x60); if(v) m|=1u<<n; else m&=~(1u<<n); *out=m; return 1; }
