extern "C" void sub_140175be0(void *);
struct Array {
    void *data;
    __int64 count, capacity;
    ~Array() { if (capacity >= 0) sub_140175be0(data); }
};
struct sub_1409256a0 { char prefix[0x50]; Array first; char gap[0x10]; Array second; ~sub_1409256a0(); };
sub_1409256a0::~sub_1409256a0() {}
