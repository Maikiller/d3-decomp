struct sub_140bdba10 {
    void **obj;
    void *value;
    ~sub_140bdba10();
};

sub_140bdba10::~sub_140bdba10() {
    ((void (*)(void *, void *))(*(void ***)obj)[7])(obj, value);
}
