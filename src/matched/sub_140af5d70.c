typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct N { struct N *next; u64 key; void *val; } N;
typedef struct T { u64 size; N **tab; } T;
void *sub_140af5d70(T *t, u64 *k)
{
    N **pp, *n;
    u64 a;
    if (!t->tab) return 0;
    a = *k;
    pp = &t->tab[a & (t->size - 1)];
    for (n = *pp; n; n = *pp) {
        if (a == n->key) break;
        pp = &n->next;
    }
    n = *pp;
    return n ? n->val : 0;
}
