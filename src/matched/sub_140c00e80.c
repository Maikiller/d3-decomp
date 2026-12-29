struct sub_140c00eb0 {
    char d[0x10];
    ~sub_140c00eb0();
};
struct Owner {
    char data[0x18];
    sub_140c00eb0 items[0x10];
    ~Owner() {}
};
extern "C" void sub_140c00e80(Owner *p) {
    p->~Owner();
}
