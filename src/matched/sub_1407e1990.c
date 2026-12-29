extern "C" { extern void *g_1417a0180; void sub_1406ff870(void *, void **); }
struct Ref {
    int owned; void *ptr;
    Ref(const Ref &o) : owned(0), ptr(o.ptr) {}
    ~Ref() { if (owned && ptr) { void *q = ptr; sub_1406ff870(g_1417a0180, &q); } }
};
extern "C" float sub_1407e03f0(void *, Ref, int, int, int, int);
extern "C" int sub_1407e1990(void *p, Ref r)
{
    return sub_1407e03f0(p, r, 0x502d0, -1, -1, 0) > 9.99999997e-07f;
}
