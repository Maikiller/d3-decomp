struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140bd5a00(void *, int);
struct sub_140bd6310 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140bd6310();
};
sub_140bd6310::~sub_140bd6310() {
    if (data) {
        sub_140bd5a00(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
