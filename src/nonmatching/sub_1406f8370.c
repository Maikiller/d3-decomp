struct E;
struct S;
struct L;
struct O {
    virtual void v0();
    virtual void v1();
    virtual int size();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual int m(void*, S*, void*);
};
struct S { char p[0x38]; O* obj; int x; int count; };
struct L { char b[0xc0]; };
struct R { int a; int bytes; };
extern "C" int sub_140189ca0(void*, unsigned*, __int64);
extern "C" void sub_140189640(L*, O*, int);
extern "C" R* sub_140189840(S*, void*);
extern "C" int sub_1406f8370(void* u, char** pa, S* s, void* c)
{
    char* a = *pa;
    O* o = s->obj;
    unsigned n;
    int r = sub_140189ca0(c, &n, 8);
    if (r)
        return r;
    R* x = sub_140189840(s, pa);
    int step = o->size();
    x->bytes = step * n;
    L loc;
    sub_140189640(&loc, o, 0);
    for (unsigned i = 0; i < n; i++) {
        r = o->m(a + i * step, s, c);
        if (r)
            return r;
    }
    return 0;
}
