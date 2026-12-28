extern void sub_140175be0(void *p);

struct B { ~B(); char pad[0x18]; };
#pragma code_seg(".helper")
struct Arr {
    void *p;
    __int64 n;
    __int64 cap;
    ~Arr() { if (cap >= 0) { sub_140175be0(p); p = 0; } }
};
#pragma code_seg()
struct D : B { Arr a; ~D(); };

D::~D() {}
