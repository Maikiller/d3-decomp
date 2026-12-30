extern "C" void sub_140175be0(void *);
struct Buffer {
    void *data;
    __int64 size, capacity;
    ~Buffer() {
        if (capacity >= 0) sub_140175be0(data);
    }
};
struct Pair { Buffer first; char gap[0x10]; Buffer second; };
struct sub_140aa7120 {
    Pair pair;
    ~sub_140aa7120();
};
sub_140aa7120::~sub_140aa7120() {}
