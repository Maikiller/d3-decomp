extern "C" void sub_1409356b0(void *);
extern "C" void sub_14095a2d0(void *);
struct A { char data[0x28]; ~A() { sub_1409356b0(this); } };
struct B { char data[0x30]; ~B() { sub_14095a2d0(this); } };
struct Callback {
    void (**table)(void *, int, int);
    char data[0x18];
    ~Callback() { (*table)(data, 0, 0); }
};
struct sub_140e026b0 { void *header; Callback cb; A a; B b; A c; ~sub_140e026b0(); };
sub_140e026b0::~sub_140e026b0() {}
