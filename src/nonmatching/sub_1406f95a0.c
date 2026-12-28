typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
static __forceinline int byte(void *s) { return (u8)sub_140189c10(s); }
static __forceinline u32 rnd(void *s, u32 n) { u32 m = n + 1; u32 x = sub_140189c10(s); if (m & (m - 1)) x %= m; else x &= m - 1; return x; }
void f(void *a, u8 *p, char *d, void *s)
{
    u32 n = F(u32, d, 0x44);
    u32 x = rnd(s, n);
    u32 i;
    for (i = 0; i < x; i++)
        *p++ = byte(s);
}
