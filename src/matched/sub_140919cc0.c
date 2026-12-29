extern "C" void sub_140175be0(void *);
struct sub_14017b820 {
    char *p; unsigned __int64 size; long long cap; char buf[0x10];
    sub_14017b820(const char *, unsigned __int64);
    ~sub_14017b820() { if (cap >= 0) sub_140175be0(p); }
};
struct V { const char *p; unsigned __int64 n; };
struct In2 { void *x; V v; };
extern "C" char sub_140917f40(In2 *, V *);
struct Key {
    int a, b;
    sub_14017b820 s1, s2;
    Key(const V &x, const V &y) : a(2), b(2), s1(x.p, x.n), s2(y.p, y.n) {}
};
struct Obj { void *sub_140919640(const V &); void *sub_1409193c0(Key *); void sub_140919880(void *, void *, void *); };
extern "C" void sub_140919cc0(Obj *self, In2 *a, V *b, void *c)
{
    if (sub_140917f40(a, b)) {
        void *v = self->sub_140919640(a->v);
        void *r;
        {
            Key k(*b, a->v);
            r = self->sub_1409193c0(&k);
        }
        self->sub_140919880(v, r, c);
    }
}
