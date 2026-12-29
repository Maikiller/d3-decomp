extern "C" void sub_140119760(void *);
extern "C" unsigned char sub_14011b690(void *, void *);
extern "C" void sub_14011a4e0(void *);
struct Obj {
    char d;
    Obj() { sub_140119760(this); }
    ~Obj() { sub_14011a4e0(this); }
};
struct Params {
    unsigned size;
    void *arg;
    char rest[0xc0];
};
extern "C" unsigned char sub_14011ceb0(void *arg) {
    Obj o;
    Params p;
    p.size = 0x60;
    p.arg = arg;
    return sub_14011b690(&o, &p);
}
