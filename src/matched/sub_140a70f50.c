extern "C" void sub_140a5ce60(void *, void *, void *);
#pragma code_seg(".aux")
struct Value {
    __forceinline Value(void *key, void *source) { sub_140a5ce60(this, key, source); }
    ~Value();
};
#pragma code_seg()
struct Container {
    Value sub_140a70f50(void *key);
};
Value Container::sub_140a70f50(void *key) {
    return Value(key, (char *)this + 0x8);
}
