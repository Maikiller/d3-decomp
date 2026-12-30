void sub_140175be0(void *);
struct Buffer {
    void *data;
    __int64 size, capacity;
    ~Buffer() { if (capacity >= 0) sub_140175be0(data); }
};
struct Pair { Buffer first; char gap[0x10]; Buffer second; };
struct sub_14056b050 { union { Pair value; }; char gap[0x10]; bool active; ~sub_14056b050(); };
sub_14056b050::~sub_14056b050() {
    if (active) value.~Pair();
}
