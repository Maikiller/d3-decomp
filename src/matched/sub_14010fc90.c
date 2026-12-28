typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int __cdecl strcmp(const char*, const char*);
#pragma intrinsic(strcmp)
unsigned char sub_14010fc90(const char *a, const char *b) { if (a && b) return strcmp(a, b) == 0; return 0; }
