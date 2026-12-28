extern "C" {
    void sub_1409353b0(void *);
    void sub_1409356b0(void *);
    void sub_140175be0(void *);
    void sub_14056ae80(void *);
}
struct Ops {
    void (*invoke)(void *, int, int);
};
struct Callback {
    Ops *ops;
    char data[0x10];
    ~Callback() { ops->invoke(data, 0, 0); }
};
struct Member {
    char data[0x18];
    ~Member() { sub_14056ae80(this); }
};
struct Storage {
    void *data;
    __int64 count, capacity;
    char extra[0x10];
    ~Storage() {
        if (capacity >= 0)
            sub_140175be0(data);
    }
};
struct First {
    char data[0x28];
    ~First() { sub_1409356b0(this); }
};
struct Second {
    ~Second() { sub_1409353b0(this); }
};
struct sub_140dfa4c0 {
    void *header;
    Callback callback;
    Member member;
    Storage storage;
    First first;
    Second second;
    ~sub_140dfa4c0();
};
sub_140dfa4c0::~sub_140dfa4c0() {}
