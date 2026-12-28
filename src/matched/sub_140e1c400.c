struct sub_14092f430 { char d[0x8]; ~sub_14092f430(); };
struct Func {
    void (**vt)(void *, int, int);
    char buf[0x18];
    ~Func() { (*vt)(buf, 0, 0); }
};
struct Member { char head[8]; Func f; sub_14092f430 x; };
struct sub_140e1c400 { void *header; Member m; ~sub_140e1c400(); };
sub_140e1c400::~sub_140e1c400() {}
