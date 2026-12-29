extern "C" { void *sub_140175460(unsigned __int64); extern int *g_1416c5c80; }
struct S {
    int v;
    static void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    S() : v(-1) {}
};
extern "C" void sub_14045faa0()
{
    g_1416c5c80 = (int *)new S;
}
