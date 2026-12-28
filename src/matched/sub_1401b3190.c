typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_1401b56c0(void*); void sub_1406fd2e0(void*,int,int,void*,int);
void sub_1401b3190(void *a, int b, int c, void *d, int e){ sub_1406fd2e0(a,b,c,d,sub_1401b56c0(d)); }
