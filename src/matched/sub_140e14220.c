extern "C" char g_140fea350[];
extern "C" void *sub_140175c00(unsigned __int64, unsigned __int64, const char *, int);
extern "C" void sub_140175be0(void *);
typedef void (*Ops)(void *, const void *, int);
struct Small {
    void *a; Ops *ops; char st[0x10];
    Small(const Small &o) { Ops f = *o.ops; f(st, o.st, 1); a = o.a; ops = o.ops; }
    ~Small() { (*ops)(st, 0, 0); }
};
inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_140f17810 {
    char d[0x28];
    sub_140f17810(const sub_140f17810 &);
    ~sub_140f17810() { sub_140f17e20(); }
    void sub_140f17e20();
};
struct Shared { virtual ~Shared(); int refs; };
struct Ref {
    Shared *p;
    Ref(const Ref &o) : p(o.p) { if (p) ++p->refs; }
    ~Ref() { Shared *t = p; if (t && --t->refs == 0) delete t; }
};
struct W {
    union { sub_140f17810 y; };
    W(const W &o) { new (&y) sub_140f17810(o.y); }
    ~W() { y.~sub_140f17810(); }
};
struct S {
    Small fn;
    W w;
    Ref ref;
    char pad[0x10];
    void *z;
    S(const S &o) : fn(o.fn), w(o.w), ref(o.ref), z(o.z) {}
};
struct Bound {
    void *q; S s;
    Bound(const Bound &o) : q(o.q), s(o.s) {}
    void operator delete(void *p) { sub_140175be0(p); }
};
extern "C" void sub_140e14220(Bound **a, Bound **b, int op) {
    switch (op) {
    case 0: { Bound *p = *a; p->~Bound(); sub_140175be0(p); } break;
    case 1: { void *m = sub_140175c00(0x70, 8, g_140fea350, 0xc4); const Bound &src = **b; *a = new (m) Bound(src); } break;
    case 2: *a = *b; break;
    case 3: *b = *a; break;
    }
}
