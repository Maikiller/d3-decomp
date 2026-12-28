typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
extern void *g_14146e2b8; int sub_14017de10(void*,void*,...);
void sub_140186770(void *a, void *b, float *p, void *s){ sub_14017de10(s,g_14146e2b8,(double)p[0],(double)p[1],(double)p[2],(double)p[3]); }
