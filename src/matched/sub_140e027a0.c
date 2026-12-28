extern "C" void sub_1409356b0(void *), sub_14095a2d0(void *), sub_140175be0(void *);
struct Callback {
    void *context;
    void (**ops)(void *, int, int);
    ~Callback() {
        (*ops)((char *)this + 0x10, 0, 0);
    }
};
struct Buffer {
    void *data;
    __int64 capacity, tag;
    ~Buffer() {
        if (tag >= 0) sub_140175be0(data);
    }
};
struct Field {
    ~Field() {
        sub_14095a2d0(this);
    }
};
struct sub_140e027a0 {
    Callback cb;
    char state[0x18];
    Buffer buffer;
    char meta[0x10];
    Field field;
    ~sub_140e027a0();
};
sub_140e027a0::~sub_140e027a0() {
    sub_1409356b0((char *)this + 0x80);
}
