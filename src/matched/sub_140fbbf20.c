struct E {}; struct V { int* p; unsigned __int64 n; unsigned __int64 cap; };
extern "C" V g_141791580; extern "C" void sub_140113190(int*, int*, E); extern "C" void sub_140175be0(void*);
extern "C" void sub_140fbbf20() { E e; sub_140113190(g_141791580.p, g_141791580.p + g_141791580.n, e); if (!(g_141791580.cap & 0x8000000000000000ui64)) { sub_140175be0(g_141791580.p); g_141791580.p = 0; } }
