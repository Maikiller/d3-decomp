typedef int (*VF)(void *);
struct E { char p[12]; int v; };
#pragma code_seg(".x")
struct A { struct E *items; __forceinline struct E *get(__int64 k) { struct E *e = items + k; if (e->v != -1) return e; return 0; } };
#pragma code_seg()
struct E *sub_140393440(char *self, int t)
{
    int i = (*(VF **)self)[102](self);
    A *a = (A *)(self + (__int64)i * 0x30a0 + 0x3370);
    if (a->items) return a->get(t);
    return 0;
}
