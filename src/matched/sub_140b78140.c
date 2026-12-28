struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140b77c00(void *, int);
struct sub_140b78140 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140b78140();
};
sub_140b78140::~sub_140b78140() {
    if (data) {
        sub_140b77c00(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
