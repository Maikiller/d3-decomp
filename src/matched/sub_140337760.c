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
struct sub_140337760 {
    __int64 key;
    Pair value;
    ~sub_140337760();
};
sub_140337760::~sub_140337760() {
}
