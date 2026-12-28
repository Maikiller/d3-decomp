struct S { int a; int b; int c; unsigned t; };
void sub_140eac610(int, int, int, int *, void *);
int sub_140eac530(int);
int f(void *u, S *s, void *w, int n, void **o1, unsigned *o2)
{
    int tmp;
    *o1 = (char *)s + 0x10;
    sub_140eac610(s->a, s->b, n, (int *)&o1, &tmp);
    *o2 = sub_140eac530(s->t) * *(int *)&o1;
    switch (s->t) { case 9: case 10: case 11: case 12: case 43: *o2 >>= 2; }
    return 1;
}
