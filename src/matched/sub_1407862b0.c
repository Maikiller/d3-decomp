struct M8 { char d[0x28]; M8(); ~M8(); };
extern "C" void sub_1407c2c00(void *);
struct A { virtual ~A() {} };
struct B : A {};
struct C : B {
    M8 m;
    __int64 a, b; int c; __int64 pad; __int64 d, e; int f;
    C();
};
C::C() : a(0), b(0), c(0), d(0), e(0), f(0) { sub_1407c2c00(this); }
