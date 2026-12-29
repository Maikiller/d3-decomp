extern "C" void sub_1402a2650(void *, const void *);
extern "C" void sub_14017da80(void *, const void *);
struct A {
    char d[0x2d0];
    A(const A &o) { sub_1402a2650(this, &o); }
    ~A();
};
struct B {
    char d[0x18];
    B(const B &o) { sub_14017da80(this, &o); }
    ~B();
};
struct Elem {
    A a;
    B b;
};
inline void *operator new(unsigned __int64, void *p) { return p; }
extern "C" Elem *sub_1402f52b0(Elem *first, Elem *last, Elem *dest) {
    for (; first != last; ++first, ++dest)
        new (dest) Elem(*first);
    return dest;
}
