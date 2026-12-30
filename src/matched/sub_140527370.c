struct A { char d[0x18]; A(); ~A(); };
struct B { char d[0x2d0]; B(); ~B(); };
struct W { B b; W() {} ~W() {} };
struct Pair { int n; void *p; Pair() : n(0), p(0) {} };
struct Loc {
    void *p;
    A a;
    A a2;
    B b;
    W w;
    Pair x;
    Pair y;
    Loc() : p(0) {}
};
struct Obj {
    virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();
    virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();
    virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();
    virtual int get(void *, Loc *);
};
extern "C" int sub_140527370(Obj *self, void *arg) {
    Loc l;
    return self->get(arg, &l);
}
