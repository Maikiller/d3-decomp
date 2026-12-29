extern "C" void sub_14017db80(void *);
struct A { char d[0x20 - 0x8]; ~A() { sub_14017db80(this); } };
struct B { char d[0x38 - 0x20]; ~B() { sub_14017db80(this); } };
struct C { char d[0x60 - 0x38]; ~C() { sub_14017db80(this); } };
struct T { char head[0x8]; A a; B b; C c; };
extern "C" void sub_140209a90(T *first, T *last) { for (; first != last; ++first) first->~T(); }
