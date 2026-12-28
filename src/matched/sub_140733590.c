typedef struct { int a, b; } P;
int sub_140701fe0(int);
void sub_140733590(void *a, void *b, void *c, void (*fn)(P *, int, void *), void *ctx)
{
    P p;
    int r = sub_140701fe0(0);
    p.a = 0x15;
    p.b = r;
    fn(&p, 0, ctx);
}
