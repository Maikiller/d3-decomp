extern "C" int sub_1401244f0();
struct sub_1401203e0 {
    char data[0x28];
    sub_1401203e0();
    ~sub_1401203e0();
};
struct sub_140146190 : sub_1401203e0 {
    void *a, *b, *c;
    int flags, id;
    sub_140146190();
};
sub_140146190::sub_140146190() : a(0), b(0), c(0), id(sub_1401244f0()) {}
