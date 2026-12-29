void sub_140b7c500(void*), sub_140113190(void*);
struct A {
    char data[0x10];
    ~A();
};
struct B {
    ~B();
};
struct Wrap {
    B b;
};
struct sub_140b7c1d0 {
    char data[0x10];
    A a;
    Wrap w;
    ~sub_140b7c1d0();
};
sub_140b7c1d0::~sub_140b7c1d0() {
    sub_140b7c500(this);
    sub_140113190(this);
}
