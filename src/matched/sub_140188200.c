typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void *sub_14017dce0(void*); int sub_14013df90(void*,const char*,...); extern const char g_140fd1aa8[];
void sub_140188200(void *a, void *b, u8 *c, void *s){
 u32 v=0; sub_14013df90(sub_14017dce0(s),g_140fd1aa8,&v);
 c[3]=(u8)(v>>24); c[0]=(u8)(v>>16); c[1]=(u8)(v>>8); c[2]=(u8)v; }
