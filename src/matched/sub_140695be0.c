int sub_140214e90(void* o);
int sub_14071df70(void* p);
struct C {
    virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();
    virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();
    virtual int m(void* b, void* c, void** out);
    int f(void* b, void* c);
};
extern "C" int sub_140695be0(C* o, void* b, void* c)
{
    void* out;
    if (sub_140214e90(o) && o->m(b, c, &out))
        return sub_14071df70(&out) != 0;
    return 0;
}
