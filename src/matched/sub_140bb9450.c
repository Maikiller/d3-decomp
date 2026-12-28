struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140bb7000(void *, int);
struct sub_140bb9450 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140bb9450();
};
sub_140bb9450::~sub_140bb9450() {
    if (data) {
        sub_140bb7000(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
