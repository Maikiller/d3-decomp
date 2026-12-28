struct Base;
extern Base *g_1417f0090;
void *operator new(unsigned __int64);
void operator delete(void *);
int sub_14017d940(int);
struct Base {
    int type; Base *next;
    Base(int t) { type = t; next = g_1417f0090; g_1417f0090 = this; }
    virtual void f0();
};
struct D : Base {
    int a, b, c;
    D(int x, int y) : Base(1) { a = x; b = y; c = sub_14017d940(y - x) + 1; }
    virtual void f0();
};
Base *sub_1408c0700(int, Base *);
D *sub_1408c01a0(int x, int y)
{
    D *p;
    for (p = (D *)sub_1408c0700(1, 0); p; p = (D *)sub_1408c0700(1, p))
        if (p->a == x && p->b == y) return p;
    return new D(x, y);
}
