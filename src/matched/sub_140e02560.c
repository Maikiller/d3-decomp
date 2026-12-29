struct sub_14095a2d0 { ~sub_14095a2d0(); };
struct sub_140ee4dd0 { ~sub_140ee4dd0(); };
struct Fn {
    void (**vt)(void *, void *, int);
    char st[0x10];
    ~Fn() { vt[0](st, 0, 0); }
};
struct sub_140e02560 {
    char pad0[0x8];
    Fn f;
    sub_140ee4dd0 a;
    char pad1[0x70 - 0x20 - 1];
    sub_14095a2d0 b;
    ~sub_140e02560();
};
sub_140e02560::~sub_140e02560() {}
