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
    virtual void m(void*, E*, void*);
};
struct T { virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3(); virtual void t4(); virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9(); virtual void t10(); virtual void t11(); virtual int ok(void*); };
struct E { void* p0; O* obj; int off; };
extern "C" E* sub_140188d10(void*, int);
extern "C" int sub_1406f9980(void*, void*);
extern "C" int sub_140189850(E*);
struct C { char p[0x18]; void* f; };
extern "C" void* qword_1413fc718;
extern "C" const char* sub_14017dce0(void*);
extern "C" void sub_140163110(void*, const char*, const char*, int);
extern "C" const char unk_14107bc08[];
extern "C" void sub_1406f7a50(T* t, char* base, void* s, C* c)
{
    if (t->ok(s)) {
        if (t == qword_1413fc718) {
            int v = *(int*)base;
            const char* n = sub_14017dce0(c);
            sub_140163110(c->f, unk_14107bc08, n, v);
        } else {
            int i = 1;
            E* e = sub_140188d10(t, 0);
            while (e->p0) {
                e->obj->m(base + e->off, e, c);
                int j = i++;
                e = sub_140188d10(t, j);
            }
        }
    }
}
