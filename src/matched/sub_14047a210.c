void sub_140175be0(void*);
struct Field {
    ~Field();
};
struct Inner {
    Field field;
};
struct Wrapper {
    Inner value;
};
struct Base {
    void *p;
    __int64 size, capacity;
    ~Base() {
        if (capacity>=0) sub_140175be0(p);
    }
};
struct sub_14047a210 : Base {
    char rest[0x10];
    Wrapper w;
    ~sub_14047a210();
};
sub_14047a210::~sub_14047a210() {
}
