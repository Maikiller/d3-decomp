struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140b92ad0(void *, int);
struct sub_140b9eca0 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140b9eca0();
};
sub_140b9eca0::~sub_140b9eca0() {
    if (data) {
        sub_140b92ad0(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
