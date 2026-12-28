typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_1406feae0(void*,void*,void*,void*,int,int,u64); void sub_1401b8260(void*,u64,void*);
void sub_1401b7920(char *a, void *b, u64 *c, void *d, int e, int f, u64 g){
 sub_1406feae0(a,b,c,d,e,f,g); sub_1401b8260(a,*c,a+0xa8); }
