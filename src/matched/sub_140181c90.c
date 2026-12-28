struct E;
struct T { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void m(E *, char *); };
struct E { void *p0; T *t; int off; };
struct B { char pad[0x18]; void *p18; };
struct O { virtual void v0(); virtual void v1(); virtual int v2(); };
extern "C" E *sub_140188d10(O *, int);
extern "C" void sub_1401754a0(void *, const void *, __int64);
struct F { virtual void v0(); virtual void v1(); virtual int v2(); char pad[0x48]; void (*fn)(B *, char *); };
extern "C" void sub_140181c90(F *f, B *b, char *dst)
{
    if (f->fn) {
        f->fn(b, dst);
        return;
    }
    O *o = (O *)f;
    int n = o->v2();
    if (!b->p18) {
        for (unsigned int i = 0; sub_140188d10(o, i)->p0; ++i) {
            E *e = sub_140188d10(o, i);
            e->t->m(e, dst + e->off);
        }
    } else {
        sub_1401754a0(dst, b->p18, n);
    }
}
