struct Base;
extern Base *g_1417f0090;
void *operator new(unsigned __int64);
void operator delete(void *);
struct Base {
    int type; Base *next;
    Base(int t) { type = t; next = g_1417f0090; g_1417f0090 = this; }
    virtual void f0();
};
struct D : Base {
    int a;
    D() : Base(3) { a = 0x10; }
    virtual void f0();
};
Base *sub_1408c0700(int, Base *);
Base *sub_1408c0250(void)
{
    Base *p = sub_1408c0700(3, 0);
    if (!p) p = new D();
    return p;
}
