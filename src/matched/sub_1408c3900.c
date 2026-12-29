extern "C" void sub_140175470(char *);
struct Storage {
    int state, flags;
    void *owner;
    char *data;
    ~Storage() {
        char *p = (char *)this;
        if (*(char **)(p + 0x10)) {
            sub_140175470(*(char **)(p + 0x10));
            *(char **)(p + 0x10) = 0;
        } *(int *)(p + 0x4) &= 1;
    }
};
struct sub_1408c3900 : Storage { ~sub_1408c3900();
};
sub_1408c3900::~sub_1408c3900() {}
