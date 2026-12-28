typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
__forceinline void put(char *d, int &i, char c) { if (c) d[i++] = c; }
int sub_14017ef50(const char *s, char *d, u64 n) { if (n < 5) return 0; u32 i = 0; if (s[3]) { d[i] = s[3]; i++; } if (s[2]) { d[i] = s[2]; i++; } if (s[1]) { d[i] = s[1]; i++; } if (s[0]) { d[i] = s[0]; i++; } d[i] = 0; return 1; }
