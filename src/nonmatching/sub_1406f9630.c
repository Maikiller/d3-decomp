typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
extern void sub_1401896a0(E *); extern void sub_140189860(E *, void *); extern void sub_140189640(E *, void *, int);
static __forceinline u32 rnd(void *s, u32 n) { u32 m = n + 1; u32 x = sub_140189c10(s); if (m & (m - 1)) return x % m; return x & (m - 1); }
void f(void *a, char *p, char *d, void *s)
{
    void *t = F(void *, d, 0x38);
    u32 n = F(u32, d, 0x44);
    int sz = ((int (*)(void *))VF(t, 0x10))(t);
    E tmp;
    int i;
    if (d[0x30] & 8) {
        u32 m = n + 1;
        u32 x = sub_140189c10(s);
        if (m & (m - 1)) n = x % m; else n &= x;
        *(int *)(p + F(int, d, 0x48)) = n;
    }
    sub_140189640(&tmp, t, 0);
    for (i = 0; i < (int)n; i++) {
        ((void (*)(void *, char *, char *, void *))VF(t, 0x110))(t, p, d, s);
        p += sz;
    }
}
