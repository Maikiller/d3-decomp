typedef struct { int a, b, c, d; } V;
void sub_140188410(void *self, const V *s, void *x, char *base, unsigned off)
{
    V *d = (V *)(base + off);
    d->d = s->d;
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
}
