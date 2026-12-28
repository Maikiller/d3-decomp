struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140b77c60(void *, int);
struct sub_140b78170 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140b78170();
};
sub_140b78170::~sub_140b78170() {
    if (data) {
        sub_140b77c60(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
