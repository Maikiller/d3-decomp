extern "C" void sub_140a5db10(void *, void *, void *);
#pragma code_seg(".aux")
struct Value {
    __forceinline Value(void *key, void *source) { sub_140a5db10(this, key, source); }
    ~Value();
};
#pragma code_seg()
struct Container {
    Value sub_140a5d6f0(void *key);
};
Value Container::sub_140a5d6f0(void *key) {
    return Value(key, (char *)this + 0x8);
}
