extern "C" void sub_1401ff980(void *);
extern "C" void sub_14017db80(void *);
struct A { char d[0x18]; ~A() { sub_14017db80(this); } };
struct B { char d[0x2d0]; ~B() { sub_1401ff980(this); } };
struct CB { char d[0x2f0]; ~CB() { sub_1401ff980(this); } };
struct C : CB { ~C() {} };
struct T { __int64 q; A a; A b; B c; C e; ~T() {} };
__forceinline void destroy(T *first, T *last) { for (; first != last; ++first) first->~T(); }
extern "C" void sub_1402ffe90(T *first, T *last) { destroy(first, last); }
