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
    virtual void m(int, void*, void*, void*);
};
struct T { virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3(); virtual void t4(); virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9(); virtual void t10(); virtual void t11(); virtual void t12(); virtual int ok(void*); };
struct S { char p[0x38]; O* obj; int x; int count; };
struct L { char p0[8]; O* obj; char b[0xb0]; };
extern "C" void sub_1401896a0(L*);
extern "C" void sub_140189860(L*, S*);
extern "C" void sub_1406f8630(T* t, int v, char* p, S* s, void* d)
{
    if (t->ok(s)) {
        int n = s->count;
        L loc;
        sub_1401896a0(&loc);
        sub_140189860(&loc, s);
        O* o = loc.obj;
        int step = o->size();
        for (int i = 0; i < n; i++) {
            o->m(v, p, &loc, d);
            p += step;
        }
    }
}
