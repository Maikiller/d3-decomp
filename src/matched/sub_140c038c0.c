extern "C" void sub_140c04e50(void *);
extern "C" void *sub_140c14c70(void *);
extern "C" int sub_140c04d20(void *, void *, void *), sub_140c03770(void *, void *);
struct S { char pad[0x10]; int f10; int f14; };
extern "C" int sub_140c038c0(S *s, void *a, int b, int c, void *d) {
    sub_140c04e50(s);
    s->f10 = b;
    s->f14 = c;
    if (!sub_140c14c70(a)) {
        if (s->f10 == 2) return 9;
        int r = sub_140c04d20(s, a, d);
        if (r) return r;
    }
    int r = sub_140c03770(s, a);
    if (r) sub_140c04e50(s);
    return r;
}
