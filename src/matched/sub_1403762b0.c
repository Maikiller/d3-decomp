extern "C" void sub_140175be0(void *);
struct String {
    void *data;
    __int64 length, capacity;
    char local[0x10];
    ~String() {
        if (capacity >= 0)
            sub_140175be0(data);
    }
};
struct Message {
    void *base;
    String a, b, c, d, e, f, g, h, i;
    ~Message();
};
Message::~Message() {}
