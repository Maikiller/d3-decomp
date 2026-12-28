struct X { virtual void v0(); virtual void v1(); virtual int v2(); };
struct A { char pad[0x50]; int f50; };
extern "C" X *sub_1408c70f0(int);
extern "C" void sub_1406ded30(void *, int, int, void *);
extern "C" void sub_1406fec30(A *a, void *b, void *c)
{
    sub_1406ded30(b, 0, sub_1408c70f0(a->f50)->v2(), c);
}
