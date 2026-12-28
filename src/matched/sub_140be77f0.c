struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140be7550(void *, int);
struct sub_140be77f0 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140be77f0();
};
sub_140be77f0::~sub_140be77f0() {
    if (data) {
        sub_140be7550(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
