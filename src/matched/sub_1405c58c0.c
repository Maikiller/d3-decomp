struct O {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int v16(int);
};
extern "C" int sub_14019cd20(void *);
extern "C" O *sub_140197d90(void *);
extern "C" void *sub_140197f00(void *);
extern "C" void sub_1405c6230();
extern "C" void sub_1405c6250();
extern "C" void sub_1405c6280();
struct W { template<class A> __forceinline void r(A a, A b, A c) { sub_14050af80(a, 0, 0, b, c); } void sub_14050af80(void *, int, int, void *, void *); };
extern "C" void sub_1405c58c0(void *x)
{
    if (sub_14019cd20(x)) {
        O *o = sub_140197d90(x);
        int (*fn)(O *, int) = *(int (**)(O *, int))(*(char **)o + 0x80);
        if (fn(o, 0xd))
            ((W *)sub_140197f00(x))->r((void *)sub_1405c6230, (void *)sub_1405c6280, (void *)sub_1405c6250);
    }
}
