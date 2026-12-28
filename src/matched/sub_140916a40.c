typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *next; u32 key; u32 pad; u64 val; } N;
typedef struct { u64 p; u64 cap; N **b; } M;
u64 sub_140916a40(M *m, u32 key)
{
    N *n;
    if (!m->b) n = 0;
    else {
        u64 h = key; N **pp; N *c;
        h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 33; h *= 0xc4ceb9fe1a85ec53ULL; h ^= h >> 33;
        pp = &m->b[h & (m->cap - 1)];
        while ((c = *pp) != 0 && key != c->key) pp = &c->next;
        n = *pp;
    }
    return n ? n->val : 0;
}
