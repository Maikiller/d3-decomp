struct sub_1401f7f00 { sub_1401f7f00(); ~sub_1401f7f00(); };
extern "C" char g_140fee2d0[];
extern "C" void sub_14022b5c0(void *);
struct D : sub_1401f7f00 { D(); };
D::D() {
    char *p = (char *)this;
    *(void **)p = g_140fee2d0;
    *(__int64 *)(p + 0xaa0) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xaa8) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xab0) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xab8) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xac0) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xac8) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xad4) = 0xffffffffffffffff;
    *(__int64 *)(p + 0xadc) = 0xffffffffffffffff;
    sub_14022b5c0(this);
}
