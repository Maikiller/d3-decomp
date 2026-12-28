typedef struct { int a, b; } V;
void sub_140185bb0(void *self, const V *s, void *x, char *base, unsigned off)
{
    V *d = (V *)(base + off);
    d->a = s->a;
    d->b = s->b;
}
