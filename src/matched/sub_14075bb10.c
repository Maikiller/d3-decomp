typedef unsigned __int64 u64;
#pragma pack(push,1)
typedef struct N { struct N *next; int key; u64 val; } N;
#pragma pack(pop)
extern char *g;
int sub_14075bb10(int key, u64 *out)
{
    char *m = g;
    N **b = *(N ***)(m + 0x1c0);
    if (b) {
        u64 h = (__int64)key;
        N **pp, *n;
        h ^= h >> 33; h *= 0xff51afd7ed558ccdULL;
        h ^= h >> 33; h *= 0xc4ceb9fe1a85ec53ULL;
        h ^= h >> 33;
        pp = &b[h & (*(u64 *)(m + 0x1b8) - 1)];
        for (n = *pp; n && key != n->key; n = n->next)
            pp = (N **)n;
        n = *pp;
        if (n) { *out = n->val; return 1; }
    }
    return 0;
}
