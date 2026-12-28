void sub_1401754a0(char *, void *, unsigned);
void sub_1408cdfd0(char *, unsigned);
struct B { void *a; void *b; unsigned oa, na, ob, nb; };
void sub_140733170(void *x, B *p, void *y, char *d)
{
    void *q = p->b;
    sub_1401754a0(d + p->oa, p->a, p->na);
    sub_1401754a0(d + p->ob, q, p->nb);
    sub_1408cdfd0(d + p->ob, p->nb);
}
