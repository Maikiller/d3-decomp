typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct S { char p[0x28]; u32 *t; char q[0x10]; u32 i; };
#pragma code_seg()
void sub_14014e460(S *o, u32 *a, u32 *b, u32 *c) { u32 base = o->i * 4; if (o->t[0] - base - 4 >= 4) { *a = o->t[o->i]; *c = base; *b = o->t[o->i + 1] - *a; } else { *a = 0; *b = 0; *c = 0; } }
