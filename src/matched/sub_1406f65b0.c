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
    virtual void m(void*, void*, void*, void*);
};
struct S { char p[0x38]; O* obj; int x; int count; };
struct L { char b[0xc0]; };
struct R { int a; unsigned bytes; };
extern "C" void sub_140189640(L*, O*, int);
extern "C" R* sub_140189840(S*, void*);
extern "C" void sub_1406f65b0(void* u, char** pa, char** pb, void* c, S* s)
{
    O* o = s->obj;
    int step = o->size();
    unsigned n = sub_140189840(s, pb)->bytes / step;
    L loc;
    sub_140189640(&loc, o, 0);
    if (n) {
        char* a = *pa;
        char* b = *pb;
        do {
            o->m(a, b, c, &loc);
            a += step;
            b += step;
        } while (--n);
    }
}
