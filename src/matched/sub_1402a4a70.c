typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *next; u64 key; } N;
typedef struct { char p[0x48]; u64 cap; N **b; } M;
char* sub_1402a4a70(M *m, u64 key)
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
    return n ? (char*)n + 0x10 : 0;
}
