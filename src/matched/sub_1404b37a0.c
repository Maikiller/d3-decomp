extern "C" void sub_1401bc220(void *, void **);
struct Owner {
    ~Owner();
};
Owner::~Owner() {
    char *p = (char *)this;
    void *value = nullptr;
    sub_1401bc220(p + 0x300, &value);
}
