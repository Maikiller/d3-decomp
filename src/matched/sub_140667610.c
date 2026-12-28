struct sub_14017db80 { ~sub_14017db80(); };
struct sub_1401ff980 { char data[0x2d8]; ~sub_1401ff980(); };
struct Record {
    sub_1401ff980 base;
    sub_14017db80 tail;
    ~Record() {}
};
extern void sub_140175be0(void *);
struct Array {
    void *data;
    __int64 count, capacity;
    ~Array() {
        if (capacity >= 0)
            sub_140175be0(data);
    }
};
struct Owner {
    char prefix[24];
    Array array;
    char gap[32];
    Record record;
    ~Owner();
};

Owner::~Owner() {}
