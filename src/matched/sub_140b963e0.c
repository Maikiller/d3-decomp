extern "C" void sub_140b97be0(void *);
extern "C" void sub_140180ca0(void *, __int64);
struct Buffer {
    unsigned __int64 tagged;
    __int64 size;
    ~Buffer() {
        if (!(*(unsigned char *)&tagged & 1)) {
            void *ptr = (void *)(tagged & ~1ULL);
            sub_140180ca0(ptr, size);
        }
    }
};
struct sub_140b963e0 {
    void *vtable[3];
    Buffer buffer;
    ~sub_140b963e0();
};
extern "C" char g_141172c70[];
sub_140b963e0::~sub_140b963e0() {
    vtable[0] = g_141172c70;
    sub_140b97be0(this);
}
