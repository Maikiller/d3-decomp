struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140bb7050(void *, int);
struct sub_140bb9480 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140bb9480();
};
sub_140bb9480::~sub_140bb9480() {
    if (data) {
        sub_140bb7050(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
