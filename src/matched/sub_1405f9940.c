struct S { void *a; int b[4]; void *c; };
void sub_140602ab0(void *, int *, void *, int, void *);
void sub_1405f9940(struct S *s, int x, void *y)
{
    sub_140602ab0(s->a, s->b, s->c, x, y);
}
