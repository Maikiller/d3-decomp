struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140c07b60(void *, int);
struct sub_140c08060 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140c08060();
};
sub_140c08060::~sub_140c08060() {
    if (data) {
        sub_140c07b60(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
