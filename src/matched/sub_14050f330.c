struct T { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void m48(int);
virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29();
virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void m128(int); };
struct O { char p0[0xf58]; T *a; T *b; T *c; char p1[0xf84-0xf70]; int k; };
extern "C" void sub_14022ac40(O*, int, void*);
extern "C" void sub_14022a970(O*, int);
extern "C" void sub_14050f330(O *o, int x)
{
    o->b->m128(x);
    o->a->m128(x);
    o->c->m48(x);
    if (o->k != -1) sub_14022ac40(o, 0, (char*)o + (x == 0 ? 0xf84 : 0xf7c));
    sub_14022a970(o, x);
}
