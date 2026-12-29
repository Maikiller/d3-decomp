struct Buffer {
    char data[0x28];
    ~Buffer();
};
struct Value {
    Buffer b;
};
struct Entry {
    char data[0x18];
    Value value;
};
struct Pair {
    Buffer a;
    Entry e;
};
struct sub_14060b1e0 {
    Pair pair;
    ~sub_14060b1e0();
};
sub_14060b1e0::~sub_14060b1e0() {
}
