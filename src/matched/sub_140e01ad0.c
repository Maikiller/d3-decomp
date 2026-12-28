struct sub_140f18070 { char d[0x30]; ~sub_140f18070(); };
struct sub_14095a2d0 { char d[0x8]; ~sub_14095a2d0(); };
struct Func {
    void (**vt)(void *, int, int);
    char buf[0x10];
    ~Func() { (*vt)(buf, 0, 0); }
};
struct Member { char head[8]; Func f; sub_140f18070 a; sub_14095a2d0 b; };
struct sub_140e01ad0 { void *header; Member m; ~sub_140e01ad0(); };
sub_140e01ad0::~sub_140e01ad0() {}
