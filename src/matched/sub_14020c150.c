inline void *operator new(unsigned __int64, void *p) { return p; }
struct P { int d[0x94 / 4]; };
struct M { char d[8]; void sub_1401ffc10(const M &); };
struct T { P p; M m; };
extern "C" T *sub_14020c150(T *self, const T &o)
{
    self->p = o.p;
    ((M *)((char *)self + 0x98))->sub_1401ffc10(*(const M *)((const char *)&o + 0x98));
    return self;
}
