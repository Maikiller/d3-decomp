struct sub_1409a69b0 {
    char data[0x30];
    sub_1409a69b0(const sub_1409a69b0 &);
    ~sub_1409a69b0();
};
struct Entry {
    __int64 key;
    sub_1409a69b0 value;
};
struct Value {
    sub_1409a69b0 value;
    Value(const sub_1409a69b0 &src) : value(src) {}
    ~Value();
};

extern "C" Value sub_1408b8eb0(Entry *const &it) {
    return Value(it->value);
}
