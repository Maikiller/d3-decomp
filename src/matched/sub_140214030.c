struct Value;
extern "C" void sub_14017da80(Value *, void *);
#pragma code_seg(".aux")
struct Value {
    void *state[3];
    Value(void *source) { sub_14017da80(this, source); }
    ~Value();
};
#pragma code_seg()
struct Object {
    Value sub_140214030();
};
Value Object::sub_140214030() {
    return Value((char *)this + 0x28);
}
