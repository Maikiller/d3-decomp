typedef unsigned __int64 size_t;
extern "C" void *sub_140175460(size_t);
extern "C" void sub_140175470(void *, size_t);
struct sub_140e01710 {
    void *vt; int rc; char d[0x144];
    sub_140e01710(void *, void *);
    static void *operator new(size_t n) { return sub_140175460(n); }
    static void operator delete(void *p, size_t n) { sub_140175470(p, n); }
};
struct Ref {
    sub_140e01710 *p;
    Ref(sub_140e01710 *o) : p(o) { if (p) ++p->rc; }
    ~Ref();
};
struct X { Ref sub_140e04d50(void *, void *); };
Ref X::sub_140e04d50(void *a, void *b) { return Ref(new sub_140e01710(a, b)); }
