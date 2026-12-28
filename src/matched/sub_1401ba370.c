struct Value;
extern "C" void sub_14017dac0(Value *, void *);
#pragma code_seg(".aux")
struct Value {
    void *state[3];
    Value(void *source) { sub_14017dac0(this, source); }
    ~Value();
};
#pragma code_seg()
struct Object {
    Value sub_1401ba370();
};
Value Object::sub_1401ba370() {
    return Value((char *)this + 0x8);
}
