typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
extern void *g_14146e288; char *sub_14017dce0(void*); int sub_14013df90(void*,void*,...);
int sub_140185ad0(void *a, void *b, void *s, char *p){
 void *f=g_14146e288; char *t=sub_14017dce0(s);
 return sub_14013df90(t,f,p,p+4,(u64)0,(u64)0)==2; }
