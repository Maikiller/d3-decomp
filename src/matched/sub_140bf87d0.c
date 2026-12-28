struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140bf7520(void *, int);
struct sub_140bf87d0 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140bf87d0();
};
sub_140bf87d0::~sub_140bf87d0() {
    if (data) {
        sub_140bf7520(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
