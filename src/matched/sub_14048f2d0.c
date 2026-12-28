struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(int); };
struct M { int has(); O *get(); };
struct G { int n; int pad; M m; };
struct Y { int count(); void go(int); };
struct B { char pad[0x20]; Y *y; };
struct C { char pad[0x20]; B *b; };
extern G *g;
extern C *root();
void s() {
    if (!g) return;
    if (g->m.has()) g->m.get()->v9(1);
    Y *y = root()->b->y;
    int n = y->count();
    if (g->n > n) y->go(g->n);
}
