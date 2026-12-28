typedef unsigned __int64 u64;
typedef struct { char p[0x18]; u64 a, b; } K;
typedef struct { K *a; K *b; } Pr;
extern char *g1, *g2;
u64 sub_140635bd0(char **first, char **last, Pr *pr)
{
    u64 n = 0;
    for (; first != last; ++first) {
        char *c = *(char **)(*first + 0x48);
        char *y = *(char **)((c ? c : *(char **)(g1 + 0x48)) + 0x18);
        K *x;
        if (!y) y = *(char **)(g2 + 0x18);
        x = (K *)y;
        if (x->a == pr->a->a && x->b == pr->a->b) ++n;
        else {
            K *q = pr->b;
            K *w = *(K **)((c ? c : *(char **)(g1 + 0x48)) + 0x20);
            if (!w) w = *(K **)(g2 + 0x20);
            if (w->a == q->a && w->b == q->b) ++n;
        }
    }
    return n;
}
