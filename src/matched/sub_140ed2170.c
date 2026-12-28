struct sub_1409a6ab0 { char d[0x38]; ~sub_1409a6ab0(); };
struct Func {
    struct VT { void (*f)(void *, int, int); } const volatile *vt;
    char buf[0x10];
    ~Func() { void (*f)(void *, int, int) = vt->f; f(buf, 0, 0); }
};
struct Member { sub_1409a6ab0 base; Func f; };
struct sub_140ed2170 { void *header; Member m; ~sub_140ed2170(); };
sub_140ed2170::~sub_140ed2170() {}
