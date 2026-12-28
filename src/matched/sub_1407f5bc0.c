struct D { int a, id; };
struct S { struct D *d; int total; };
int sub_1407f44d0(void *, int);
void sub_1407f5bc0(void *h, void *u, struct S *s)
{
    if (s)
        s->total += sub_1407f44d0(h, s->d->id);
}
