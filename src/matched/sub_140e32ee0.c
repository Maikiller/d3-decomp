struct Value;
extern "C" void sub_140e31340(Value *, void *);
#pragma code_seg(".aux")
struct Value {
    void *state[3];
    Value(void *source) { sub_140e31340(this, source); }
    ~Value();
};
#pragma code_seg()
struct Object {
    Value sub_140e32ee0();
};
Value Object::sub_140e32ee0() {
    return Value((char *)this + 0x18);
}
