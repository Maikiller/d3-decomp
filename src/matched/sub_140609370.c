struct S { void *a; int b, c, d; };
void sub_1406268a0(void *, int, int, int, void *);
void sub_140609370(struct S *s, void *y)
{
    sub_1406268a0(s->a, s->b, s->c, s->d, y);
}
