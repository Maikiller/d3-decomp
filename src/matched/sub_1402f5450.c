#include <new>
extern "C" void sub_1402a2650(void *, const void *);
struct B {
    char d[0x2d0];
    B(const B &o) { sub_1402a2650(this, &o); }
    ~B();
};
struct T : B {
    __int64 x;
};
extern "C" T *sub_1402f5450(T *first, T *last, T *dest)
{
    for (; first != last; ++first, ++dest)
        new (dest) T(*first);
    return dest;
}
