struct Value;
extern "C" void sub_140120fc0(Value *, void *);
#pragma code_seg(".aux")
struct Value {
    void *state[3];
    Value(void *source) { sub_140120fc0(this, source); }
    ~Value();
};
#pragma code_seg()
struct Object {
    Value sub_140e34f70();
};
Value Object::sub_140e34f70() {
    return Value((char *)this + 0x30);
}
