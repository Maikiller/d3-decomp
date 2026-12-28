extern "C" void sub_140175be0(void *);
struct A { void *data; __int64 a, cap; __forceinline ~A() { if (cap >= 0) sub_140175be0(data); } };
struct E { char p[0x10]; A arr; char r[0x40 - 0x28]; };
extern "C" void sub_140421070(E *f, E *l)
{
    for (; f != l; ++f)
        f->~E();
}
