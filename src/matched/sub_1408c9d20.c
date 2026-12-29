extern "C" void sub_140264e30(void *);
extern "C" void sub_140175be0(void *);
struct Buffer {
    void *ptr;
    __int64 count, capacity;
    ~Buffer() { if (capacity >= 0) sub_140175be0(ptr); }
};
struct sub_1408c9d20 {
    Buffer buffer;
    ~sub_1408c9d20();
};
sub_1408c9d20::~sub_1408c9d20() { sub_140264e30((char *)this + 0x28); }
