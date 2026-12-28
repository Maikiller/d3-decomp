struct B { virtual void v0(); int id; B *next; B(int i); };
extern B * volatile g_1417f0090;
inline B::B(int i) { id = i; next = g_1417f0090; g_1417f0090 = this; }
struct D : B { D() : B(4) {} virtual void v0(); };
extern B *sub_1408c0700(int a, int b);
B *sub_1408c02c0()
{
    B *p = sub_1408c0700(4, 0);
    if (!p) p = new D;
    return p;
}
