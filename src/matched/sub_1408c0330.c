struct B { virtual void v0(); int id; B *next; B(int i); };
extern B * volatile g_1417f0090;
inline B::B(int i) { id = i; next = g_1417f0090; g_1417f0090 = this; }
struct D : B { int n; D() : B(0) { n = 0x20; } virtual void v0(); };
extern B *sub_1408c0700(int a, int b);
B *sub_1408c0330()
{
    B *p = sub_1408c0700(0, 0);
    if (!p) p = new D;
    return p;
}
