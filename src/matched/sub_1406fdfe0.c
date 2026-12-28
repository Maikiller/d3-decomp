struct T { char c[0xc0]; T(const T &); };
struct O;
extern T sub_140189640(O *, int);
struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(void *, const T &, void *, void *); };
extern O *sub_1408c70f0(unsigned);
struct H { char p[0x50]; unsigned id; };
void sub_1406fdfe0(H *h, void *a, void *b, void *c)
{
    O *o = sub_1408c70f0(h->id);
    const T &t = sub_140189640(o, 0);
    o->v18(a, t, b, c);
}
