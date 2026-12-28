typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct E { u64 a[4]; u64 t; u64 f; };
#pragma code_seg()
u64 sub_14038b990(char *o) { int n = D(o,0xe4); if (n > 0) { E *e = (E*)o + ((n - 1) % 5 + 5); return e->t * 1000000 / e->f; } return 0; }
