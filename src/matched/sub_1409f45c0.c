extern "C" void sub_140175be0(void *);
struct Buffer {
    void *data;
    __int64 size, capacity;
    ~Buffer() { if (capacity >= 0) sub_140175be0(data); }
};
typedef void (*Callback)(void *, int, int);
struct Handler {
    Callback *ops;
    char state[8];
    ~Handler() { Callback f = *ops; f(state, 0, 0); }
};

struct sub_1409f45c0 { Buffer buf; char pad[0x18]; Handler handler; ~sub_1409f45c0(); };
sub_1409f45c0::~sub_1409f45c0() {}
