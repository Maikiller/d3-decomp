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
    virtual int m(void*, E*, void*);
};
struct E { void* p0; O* obj; int off; };
struct T { char p[0x20]; int count; };
extern "C" E* sub_140188d10(T*, int);
extern "C" int sub_1406f7e30(T* t, char* base, void* u, void* c)
{
    unsigned n = t->count - 1;
    for (unsigned i = 0; i < n; i++) {
        E* e = sub_140188d10(t, i);
        int r = e->obj->m(base + e->off, e, c);
        if (r)
            return r;
    }
    return 0;
}
