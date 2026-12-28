struct Owner {
    void (**table)(Owner *, void *);
};
extern "C" void sub_140baaee0(void *, int);
struct sub_140bab650 {
    Owner *owner;
    void *data;
    int size;
    ~sub_140bab650();
};
sub_140bab650::~sub_140bab650() {
    if (data) {
        sub_140baaee0(data, size);
        owner->table[0x38 / sizeof(void *)](owner, data);
    }
}
