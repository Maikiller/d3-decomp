#include <new>
extern "C" void sub_1405c7020(void *, const void *);
struct B {
    char d[0x160];
    B(const B &o) { sub_1405c7020(this, &o); }
    ~B();
};
struct T : B {
    __int64 x;
};
extern "C" T *sub_140609000(T *first, T *last, T *dest)
{
    for (; first != last; ++first, ++dest)
        new (dest) T(*first);
    return dest;
}
