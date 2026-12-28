extern "C" void sub_140175be0(void *);
struct Array {
    void *data;
    __int64 size, capacity;
    char local[0x10];
    ~Array() { if (capacity >= 0) sub_140175be0(data); }
};
struct Callback {
    void (**table)(void *, int, int);
    char data[0x18];
    ~Callback() { (*table)(data, 0, 0); }
};
struct sub_140e25850 { void *header[2]; Callback cb; Array a, b; ~sub_140e25850(); };
sub_140e25850::~sub_140e25850() {}
