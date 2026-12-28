typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *next; u32 key; u32 pad; u64 cap; struct N **b; } N;
#pragma code_seg(".h")
static __forceinline N *find(u64 cap, N **b, u32 key)
{
    u64 h; N **pp; N *c;
    if (!b) return 0;
    h = key;
    h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 33; h *= 0xc4ceb9fe1a85ec53ULL; h ^= h >> 33;
    pp = &b[h & (cap - 1)];
    while ((c = *pp) != 0 && key != c->key) pp = &c->next;
    return *pp;
}
#pragma code_seg()
typedef struct { u8 p[0x80]; u64 cap; N **b; } T;
u8 *sub_14092a510(T *t, u32 k1, u32 k2)
{
    N *n = find(t->cap, t->b, k1), *m;
    if (n && n->b) { m = find(n->cap, n->b, k2); if (m) return (u8*)&m->cap; }
    return 0;
}
