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
    virtual void m(void*, E*, void*, void*);
};
struct E { void* p0; O* obj; int off; char pad[0x1c]; unsigned int b0 : 6, b6 : 1, b7 : 3, b10 : 1; };
extern "C" E* sub_140188d10(void*, int);
extern "C" int dword_14146f1c8, dword_14146f1cc;
extern "C" void sub_1406f7540(void* list, char* base, void* u, void* c, void* d)
{
    int i = 0;
    E* e = sub_140188d10(list, 0);
    while (e->p0) {
        char* p = base + e->off;
        dword_14146f1c8 += e->b6;
        dword_14146f1cc += e->b10;
        e->obj->m(p, e, c, d);
        dword_14146f1c8 -= e->b6;
        dword_14146f1cc -= e->b10;
        e = sub_140188d10(list, ++i);
    }
}
