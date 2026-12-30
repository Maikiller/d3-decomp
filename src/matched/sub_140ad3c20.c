extern "C" void sub_140175be0(void *);
struct Buffer {
    void *ptr;
    __int64 size, capacity;
    ~Buffer() { if (capacity >= 0) sub_140175be0(ptr); }
};
typedef void (*Release)(void *, int);
struct sub_140ad3c20 {
    void *obj;
    __int64 state;
    int count;
    char mode, borrowed;
    Buffer buffer;
    ~sub_140ad3c20();
};
sub_140ad3c20::~sub_140ad3c20() {
    if (!borrowed && count > 0) (*(Release **)obj)[2](obj, count);
}
