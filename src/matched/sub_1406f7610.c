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
    virtual void m(void*, void*, void*, void*);
};
struct S { char p[0x38]; O* obj; int x; int count; };
struct L { char b[0xc0]; };
extern "C" void sub_140189640(L*, O*, int);
extern "C" void sub_1406f7610(void* u, char* p, S* s, void* c, void* d)
{
    int n = s->count;
    O* o = s->obj;
    L loc;
    int step = o->size();
    sub_140189640(&loc, o, 0);
    for (int i = 0; i < n; ++i, p += step) {
        o->m(p, &loc, c, d);
    }
}
