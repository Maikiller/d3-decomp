#pragma code_seg(".aux")
typedef unsigned long long u;
typedef struct N { struct N *next; u key; } N;
typedef struct { char pad[0x10]; u key; char pad2[0x40]; u size; N **b; } M;
static __forceinline u mix(u k)
{
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ULL;
    k ^= k >> 33;
    return k;
}
static __forceinline N *find(M *m, N **b, u key)
{
    N **pp;
    N *n;
    if (!b)
        return 0;
    pp = &b[mix(key) & (m->size - 1)];
    n = *pp;
    while (n && key != n->key) {
        pp = &n->next;
        n = *pp;
    }
    return *pp;
}
#pragma code_seg()
int sub_140527720(M *m)
{
    N **b = m->b;
    u key = *(volatile u *)&m->key;
    return find(m, b, key) != 0;
}
