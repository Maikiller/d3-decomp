typedef struct N { struct N *next; int key; int n; } N;
typedef struct T { unsigned mask; char p[0xc]; N **b; } T;
unsigned sub_140175420(int);
void sub_140257210(T*, int);
void sub_1403b61e0(T*, int, int);
static __forceinline unsigned long long Idx(T *t, unsigned long long h) { return t->mask & h; }
static __forceinline N *Find(T *t, int key)
{
    N *e;
    unsigned h = sub_140175420(key);
    unsigned m = t->mask;
    for (e = t->b[(unsigned long long)h & m]; e; e = e->next)
        if (e->key == key) return e;
    return 0;
}
void sub_1403b0c70(char *o, int key)
{
    if (o) {
        N *e = Find(*(T**)(o + 0x448), key);
        if (e) {
            int n = e->n - 1;
            T *t = *(T**)(o + 0x448);
            if (n <= 0) sub_140257210(t, key); else sub_1403b61e0(t, key, n);
        }
    }
}
