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
extern "C" E* sub_140188d10(void*, int);
extern "C" int sub_1406f9980(void*, void*);
extern "C" int sub_140189850(E*);
extern "C" int sub_1406f84f0(void* list, char* base, void* u, void* c)
{
    int k = sub_1406f9980(list, base);
    int i = 0;
    E* e = sub_140188d10(list, 0);
    while (e->p0) {
        int t = sub_140189850(e);
        if (t == -1 || t == k) {
            int r = e->obj->m(base + e->off, e, c);
            if (r)
                return r;
        }
        e = sub_140188d10(list, ++i);
    }
    return 0;
}
