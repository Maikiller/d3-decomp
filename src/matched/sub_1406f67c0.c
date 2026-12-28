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
    virtual void m(void*, void*, S*);
};
struct S { char p[0x38]; O* obj; int x; int count; };
extern "C" void sub_1406f67c0(void* u, char* p, void* c, S* s)
{
    O* o = s->obj;
    int n = s->count;
    int step = o->size();
    while (n--) {
        o->m(p, c, s);
        p += step;
    }
}
