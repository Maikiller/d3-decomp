extern "C" void sub_1402d9cb0(void *, const void *);
extern "C" void sub_14017da80(void *, const void *);
struct A {
    char d[0x58];
    A(const A &o) { sub_1402d9cb0(this, &o); }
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
extern "C" Elem *sub_1404b22f0(Elem *first, Elem *last, Elem *dest) {
    for (; first != last; ++first, ++dest)
        new (dest) Elem(*first);
    return dest;
}
