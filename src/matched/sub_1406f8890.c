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
    virtual void m(int, void*, E*, void*);
};
struct T { virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3(); virtual void t4(); virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9(); virtual void t10(); virtual void t11(); virtual void t12(); virtual int ok(void*); };
struct E { void* p0; O* obj; int off; };
extern "C" E* sub_140188d10(void*, int);
extern "C" int sub_1406f9980(void*, void*);
extern "C" int sub_140189850(E*);
extern "C" void sub_1406f8890(T* t, int v, char* base, void* s, void* d)
{
    if (t->ok(s)) {
        int k = sub_1406f9980(t, base);
        int i = 1;
        E* e = sub_140188d10(t, 0);
        while (e->p0) {
            int x = sub_140189850(e);
            if (x == -1 || x == k)
                e->obj->m(v, base + e->off, e, d);
            int j = i++;
            e = sub_140188d10(t, j);
        }
    }
}
