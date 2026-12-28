extern "C" { extern char g_140fea350[]; void *sub_140175c00(unsigned __int64, int, const char *, int); void sub_140175be0(void *); }
inline void *operator new(unsigned __int64, void *p) { return p; }
struct X { char d[0x60]; void sub_140edc590(const X &); void sub_140edc9a0(); X(const X &o) { sub_140edc590(o); } ~X() { sub_140edc9a0(); } };
struct VT { void (*f)(void *, const void *, int); };
struct Func {
    void *a;
    const VT *vt;
    char buf[0x10];
    Func(const Func &o) { void (*f)(void *, const void *, int) = ((const volatile VT *)o.vt)->f; f(buf, o.buf, 1); a = o.a; vt = o.vt; }
    ~Func() { vt->f(buf, 0, 0); }
};
struct Payload { Func f; X x; void *z; };
struct Node {
    void *head; Payload p;
    Node(Node *o) : head(o->head), p(o->p) {}
    ~Node() {}
};
extern "C" void sub_140df1cc0(Node **dst, Node **src, int op) {
    switch (op) {
    case 0:
    {
        Node *n = *dst;
        n->~Node();
        sub_140175be0(n);
    }
        break;
    case 1:
        { void *mem = sub_140175c00(0x90, 8, g_140fea350, 0xc4); Node *o = *src; *dst = new (mem) Node(o); }
        break;
    case 2:
        *dst = *src;
        break;
    case 3:
        *src = *dst;
        break;
    }
}
