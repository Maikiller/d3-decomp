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
struct sub_140934b00 {
    char d[0x28];
    sub_140934b00(const sub_140934b00 &);
    ~sub_140934b00() { sub_1409356b0(); }
    void sub_1409356b0();
};
struct Bound {
    ~Bound() { x.~sub_140934b00(); }
    void *q; Small fn; union { sub_140934b00 x; };
    Bound(const Bound &o) : q(o.q), fn(o.fn) { new (&x) sub_140934b00(o.x); }
    void operator delete(void *p) { sub_140175be0(p); }
};
__forceinline void clone(Bound **a, const Bound *const &s) { *a = new (sub_140175c00(0x50, 8, g_140fea350, 0xc4)) Bound(*s); }
extern "C" void sub_140df1830(Bound **a, Bound **b, int op) {
    switch (op) {
    case 0: { Bound *p = *a; p->~Bound(); sub_140175be0(p); } break;
    case 1: { void *m = sub_140175c00(0x50, 8, g_140fea350, 0xc4); const Bound &src = **b; *a = new (m) Bound(src); } break;
    case 2: *a = *b; break;
    case 3: *b = *a; break;
    }
}
