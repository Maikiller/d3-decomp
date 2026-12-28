struct Value;
extern "C" void sub_140b31ed0(Value *, void *);
#pragma code_seg(".aux")
struct Value {
    void *state[3];
    Value(void *source) { sub_140b31ed0(this, source); }
    ~Value();
};
#pragma code_seg()
struct Object {
    Value sub_140b556a0();
};
Value Object::sub_140b556a0() {
    return Value((char *)this + 0x38);
}
