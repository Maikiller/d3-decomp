struct A { char d[0x28]; ~A(); };
struct B { char d[0x30]; ~B(); };
struct C { char d[0x8]; ~C(); };
struct Func {
    void (**vt)(void *, int, int);
    char buf[0x10];
    ~Func() { (*vt)(buf, 0, 0); }
};
struct sub_140e02750 { char head[8]; Func f; A a; B b; C c; ~sub_140e02750(); };
sub_140e02750::~sub_140e02750() {}
