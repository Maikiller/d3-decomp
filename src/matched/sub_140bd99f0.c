struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140bd9830(void *, int);
struct sub_140bd99f0 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140bd99f0();
};
sub_140bd99f0::~sub_140bd99f0() {
    if (data) {
        sub_140bd9830(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
