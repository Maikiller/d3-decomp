struct Tag {};
struct Elem { char d[0x70]; };
extern "C" void sub_1406b87c0(Elem *, Elem *, Tag);
extern "C" void sub_140175be0(void *);
extern "C" void sub_1406bf940(void *);
struct Vec {
    Elem *p; __int64 size, cap;
    ~Vec() {
        sub_1406b87c0(p, p + size, Tag());
        if (cap >= 0) { sub_140175be0(p); p = 0; }
    }
};
struct I { char d[8]; ~I() { sub_1406bf940(this); } };
struct M { I i; ~M() {} };
struct S { Vec v; M m; };
struct sub_1409353b0 { char d[0x20]; ~sub_1409353b0(); };
struct D : sub_1409353b0 { S s; ~D(); };
D::~D() {}
