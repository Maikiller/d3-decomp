struct Value {
    void *state;
    Value(struct Interface *p);
    ~Value();
};
struct Interface {
    virtual void reserved() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void get() = 0;
};
#pragma code_seg(".aux")
inline Value::Value(Interface *p) { p->get(); }
#pragma code_seg()
struct Object {
    Value get();
};
Value Object::get() {

    Interface *p = *(Interface **)((char *)this + 0x8);
    return Value(p);
}
