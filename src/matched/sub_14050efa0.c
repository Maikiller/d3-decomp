struct sub_140229cf0 { sub_140229cf0(); ~sub_140229cf0(); };
extern "C" char g_14105cd68[];
struct L2 { void *a, *b; };
struct L1 { int a; };
extern "C" void sub_1401f0560(void *, L2 *, L1 *, void *, void *);
extern "C" void sub_14050f4f0(void *, void *, L2 *, L1 *);
struct D : sub_140229cf0 { D(void *, void *); };
D::D(void *a, void *b) {
    char *p = (char *)this;
    L2 l2;
    L1 l1;
    *(void **)p = g_14105cd68;
    *(__int64 *)(p + 0xf7c) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xf84) = 0xffffffffffffffff;
    sub_1401f0560(this, &l2, &l1, b, a);
    sub_14050f4f0(this, a, &l2, &l1);
}
