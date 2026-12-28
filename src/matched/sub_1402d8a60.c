extern "C" void sub_14017db80(void *);
extern "C" void sub_14017db80(void *);
struct S { char d[0x18]; __forceinline ~S() { sub_14017db80(this); } };
struct M { char d[0x18]; __forceinline ~M() { sub_14017db80(this); } };
struct E { S s; M m; };
inline void destroy(E *p) { p->~E(); }
extern "C" void sub_1402d8a60(E *f, E *l)
{
    for (; f != l; ++f)
        f->~E();
}
