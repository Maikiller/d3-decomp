struct N {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void f();
};
struct El { char p[0x208]; N *n; char q[8]; };
struct H { char pad[0x470]; El *arr; unsigned __int64 count; };
void G(H *h);
extern "C" void sub_1401eaac0(H *h)
{
    for (unsigned i = 0; i < h->count; i++) h->arr[i].n->f();
    G(h);
}
