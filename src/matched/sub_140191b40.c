typedef struct { char p[0x20]; unsigned a, b; int d; unsigned c; } K;
int sub_140191b40(const K *x, const K *y)
{
    if (x->a > y->a) return 1;
    if (x->a < y->a) return -1;
    if (x->b > y->b) return 1;
    if (x->b < y->b) return -1;
    if (x->c > y->c) return 1;
    if (x->c < y->c) return -1;
    if (x->d > y->d) return 1;
    return x->d < y->d ? -1 : 0;
}
