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
    char prefix[16];
    Array first;
    char gap[16];
    Array second;
    ~Owner();
};

Owner::~Owner() {}
