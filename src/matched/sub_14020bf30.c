extern "C" void sub_140175be0(void *);
struct sub_14017db80 { char d[0x8]; ~sub_14017db80(); };
struct Array {
    void *data;
    __int64 count, capacity;
    ~Array() { if (capacity >= 0) sub_140175be0(data); }
};
struct Base { char head[0x28]; sub_14017db80 s; char g0[0x28]; };
struct sub_14020bf30 { Base m; Array first; char gap[0x10]; Array second; ~sub_14020bf30(); };
sub_14020bf30::~sub_14020bf30() {}
