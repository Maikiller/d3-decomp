extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_1401203e0(void *);
extern "C" char g_140fc7498[];
struct Node { void *a, *b; };
struct L {
    Node *p; void *b, *c, *d, *e;
    L() : p(0), b(0), c(0), d(0), e(0) {
        Node *n = (Node *)sub_140175460(0x10);
        n->b = 0;
        p = n;
        n->a = this;
    }
    ~L();
};
struct B { void *vt; B() { vt = g_140fc7498; } };
struct sub_1401140f0 : B {
    char pad[0x28]; L l;
    sub_1401140f0();
};
sub_1401140f0::sub_1401140f0() {
    sub_1401203e0(pad);
}
