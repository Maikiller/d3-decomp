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
    virtual void m(void*, E*, void*, int);
};
struct T { virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3(); virtual void t4(); virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9(); virtual void t10(); virtual void t11(); virtual int ok(void*); };
struct E { void* p0; O* obj; int off; };
extern "C" E* sub_140188d10(void*, int);
extern "C" int sub_1406f9980(void*, void*);
extern "C" int sub_140189850(E*);
extern "C" void* qword_1413fc718;
extern "C" void* qword_141400890;
extern "C" void sub_140733d30(void*, void*, int);
extern "C" void sub_1407d32b0(void*, void*, int);
extern "C" void sub_1406f6a00(T* t, char* base, void* s, void* c, int arg)
{
    if (t->ok(s)) {
        if (t == qword_1413fc718)
            sub_140733d30(base, c, arg);
        else if (t == qword_141400890)
            sub_1407d32b0(base, c, arg);
        else {
            int i = 1;
            E* e = sub_140188d10(t, 0);
            while (e->p0) {
                e->obj->m(base + e->off, e, c, arg);
                int j = i++;
                e = sub_140188d10(t, j);
            }
        }
    }
}
