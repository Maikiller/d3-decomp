typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
u32 sub_14016d390(char *o) { u32 t = U(o,0x14); U(o,0x10) = 0; U(o,8) = 0; Q(o,0x20) = 0; B(o,0x30) = 0; U(o,0xc) = t; return t; }
