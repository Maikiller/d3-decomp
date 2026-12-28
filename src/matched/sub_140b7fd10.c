struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140b7faf0(void *, int);
struct sub_140b7fd10 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140b7fd10();
};
sub_140b7fd10::~sub_140b7fd10() {
    if (data) {
        sub_140b7faf0(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
