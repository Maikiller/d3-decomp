typedef struct { int a, b, c; } V;
void sub_140186360(void *self, const V *s, void *x, char *base, unsigned off)
{
    V *d = (V *)(base + off);
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
}
