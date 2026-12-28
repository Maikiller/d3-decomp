struct O { virtual void f0(); virtual int f1(void *, void *); };
O *sub_14077c4f0(unsigned);
int sub_1408c0160(void *a, unsigned *b)
{
    O *o = sub_14077c4f0(b[2] | 0xfffff000);
    return o->f1(a, b);
}
