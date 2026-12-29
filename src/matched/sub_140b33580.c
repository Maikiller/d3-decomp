struct sub_140b39b80 { ~sub_140b39b80(); };
extern "C" void sub_140175be0(void *);
struct Buffer {
    void *data;
    __int64 size, capacity;
    ~Buffer() {
        if (capacity >= 0)
            sub_140175be0(data);
    }
};
struct sub_140b33580 {
    char header[0x10];
    Buffer buffer;
    char gap[0x10];
    sub_140b39b80 other;
    ~sub_140b33580();
};
sub_140b33580::~sub_140b33580() {}
