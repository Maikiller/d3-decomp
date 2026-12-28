struct V2 { float x, y; };
struct I {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7(); virtual void b8(); virtual void b9();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7(); virtual void c8();
    virtual void m(V2 *p, V2 *q);
};
void sub_1401f05f0(void *a, V2 *p, V2 *q, float *v);
void sub_1401ed280(I *a, float *v)
{
    float *c = (float *)((char *)a + 0x498);
    if (c[0] != v[0] || c[1] != v[1] || c[2] != v[2] || c[3] != v[3]) {
        V2 p, q;
        sub_1401f05f0(a, &p, &q, v);
        a->m(&p, &q);
    }
}
