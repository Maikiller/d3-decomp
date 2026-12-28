extern "C" void sub_140264570(void *, void *, unsigned char);
extern "C" void sub_140175be0(void *);
struct X { ~X(); };
struct V { __int64 *p; __int64 n; __int64 cap; ~V() { unsigned char t; sub_140264570(p, p + n, t); if (cap >= 0) { sub_140175be0(p); p = 0; } } };
struct W { char d[0x10]; V v; ~W() {} };
void sub_14068a570(W *p) { p->~W(); }
