extern "C" void sub_140175be0(void *);
extern "C" void sub_1404badf0(void *);
struct Buffer {
    void *p;
    __int64 size, capacity;
    ~Buffer() { if (capacity >= 0) sub_140175be0(p); }
};
struct Holder {
    void *q;
    ~Holder() { if (q) sub_1404badf0(q); }
};
struct Data {
    Buffer text;
    char rest[0x18];
    Holder h;
};
struct sub_140aa74f0 {
    __int64 key;
    Data d;
    ~sub_140aa74f0();
};
sub_140aa74f0::~sub_140aa74f0() {}
