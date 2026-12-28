typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Str0 { char *p; u64 size; u64 cap; char buf[16]; __forceinline Str0() { p = buf; cap = (cap & 0x800000000000000fULL) | 0xf; cap |= 0x8000000000000000ULL; buf[0] = 0; size = 0; } ~Str0(); };

#pragma code_seg()
Str0 sub_140909780() { return Str0(); }  /* sub_140909780 */
