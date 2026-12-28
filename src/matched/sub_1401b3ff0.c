extern void *g_mgr;
struct H { void *p; __declspec(code_seg(".x")) H(void *v) : p(v) {} __declspec(code_seg(".x")) H(const H &o) : p(o.p) {} };
void *F1b(void *g, void *b, int z);
void F2(void *a, void *x, int c);
void F3(void *g, H x);
struct Guard {
    H h;
    __declspec(code_seg(".x")) Guard(void *v) : h(v) {}
    __declspec(code_seg(".x")) ~Guard() { F3(g_mgr, h); }
};
extern "C" void sub_1401b3ff0(void *a, void *b, int c)
{
    Guard g(F1b(g_mgr, b, 0));
    F2(a, g.h.p, c);
}
