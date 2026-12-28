typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_140189ea0(void*,int*);
int sub_1406f8190(void *a, u32 *b, char *c, void *d){
 int v; int r=sub_140189ea0(d,&v); if(r) return r; { u32 m=*b; int n=D(c,0x60); if(v) m|=1u<<n; else m&=~(1u<<n); *b=m; } return 0; }
