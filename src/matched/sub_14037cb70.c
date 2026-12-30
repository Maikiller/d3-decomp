struct A; struct B;
struct PoolA { A *sub_1406fe1c0(int id, int f); void sub_1406ff870(A **p); };
extern "C" PoolA *g_1414726f0, *g_14147f9e0;
struct A { void sub_1403794b0(float, float, int, B *, int *, float, float, int *, int *, float, float, float *, int, int); };
struct HA {
    A *p;
    HA(int id) : p(g_1414726f0->sub_1406fe1c0(id, 0)) {}
    ~HA() { A *t = p; g_1414726f0->sub_1406ff870(&t); }
};
struct HB {
    B *p;
    HB(int id) : p((B *)g_14147f9e0->sub_1406fe1c0(id, 0)) {}
    ~HB() { B *t = p; g_14147f9e0->sub_1406ff870((A **)&t); }
};
__forceinline void Call(A *a, float f4, float f8, int c, B *b, int *x14, float f1c, float f20, int *x24, int *x28, float f2c, float f30, float *x34, int x44, int flag) {
    a->sub_1403794b0(f4, f8, c, b, x14, f1c, f20, x24, x28, f2c, f30, x34, x44, flag);
}
#define I(o) (*(int *)(m + (o)))
#define F(o) (*(float *)(m + (o)))
extern "C" void sub_14037cb70(char *m) {
    HA a(I(0));
    HB b(I(0x10));
    Call(a.p, F(4), F(8), I(0xc), b.p, (int *)(m + 0x14), F(0x1c), F(0x20), (int *)(m + 0x24),
        (int *)(m + 0x28), F(0x2c), F(0x30), (I(0x48) & 2) ? (float *)(m + 0x34) : 0, I(0x44), I(0x48) & 1);
}
