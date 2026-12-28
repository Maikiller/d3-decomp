struct Interface {
    void *slots[0x38 / sizeof(void *)];
    void (*release)(void *, void *);
};
struct sub_140b8ff90 { ~sub_140b8ff90(); };
sub_140b8ff90::~sub_140b8ff90() {
    char *p = (char *)this;
    if (*(int *)(p + 0x14) >= 0) {
        Interface **obj = *(Interface ***)p;
        (*obj)->release(obj, *(void **)(p + 0x8));
    }
}
