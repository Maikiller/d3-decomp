struct H { unsigned short v; };
H *sub_140189b70(H *, float);
void sub_14018a0d0(void *, unsigned short, int);
struct A { char p[0x18]; unsigned n; };
struct B { char p[0x10]; unsigned long long cap, pos; };
struct C { char p[0xc]; float f; };
int sub_1408c05a0(A *a, B *b, C *c)
{
    if (a->n + b->pos > b->cap) return 0;
    H h;
    sub_140189b70(&h, c->f);
    sub_14018a0d0(b, h.v, a->n);
    return 1;
}
