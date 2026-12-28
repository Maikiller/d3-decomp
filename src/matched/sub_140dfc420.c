struct sub_14095a2d0 { char d[0x30]; ~sub_14095a2d0(); };
struct sub_1409356b0 { char d[0x8]; ~sub_1409356b0(); };
struct Func {
    void (**vt)(void *, int, int);
    char buf[0x10];
    ~Func() { (*vt)(buf, 0, 0); }
};
struct Member { char head[8]; Func f; sub_14095a2d0 a; sub_1409356b0 b; };
struct sub_140dfc420 { void *header; Member m; ~sub_140dfc420(); };
sub_140dfc420::~sub_140dfc420() {}
