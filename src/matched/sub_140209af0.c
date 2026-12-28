extern "C" void sub_14017db80(void *);
extern "C" void sub_1401ff980(void *);
struct S { char d[0x2e0]; __forceinline ~S() { sub_1401ff980(this); } };
struct M { char d[0x18]; __forceinline ~M() { sub_14017db80(this); } };
struct E { S s; M m; };
inline void destroy(E *p) { p->~E(); }
extern "C" void sub_140209af0(E *f, E *l)
{
    for (; f != l; ++f)
        f->~E();
}
