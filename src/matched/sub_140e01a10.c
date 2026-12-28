struct sub_140ee4c50 { char d[0x30]; ~sub_140ee4c50(); };
struct sub_14095a2d0 { char d[0x8]; ~sub_14095a2d0(); };
struct Func {
    void (**vt)(void *, int, int);
    char buf[0x10];
    ~Func() { (*vt)(buf, 0, 0); }
};
struct Member { char head[8]; Func f; sub_140ee4c50 a; sub_14095a2d0 b; };
struct sub_140e01a10 { void *header; Member m; ~sub_140e01a10(); };
sub_140e01a10::~sub_140e01a10() {}
