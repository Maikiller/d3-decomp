struct E {}; struct V { int* p; unsigned __int64 n; unsigned __int64 cap; };
extern "C" V g_1416ea0e0; extern "C" void sub_140113190(int*, int*, E); extern "C" void sub_140175be0(void*);
extern "C" void sub_140fba670() { E e; sub_140113190(g_1416ea0e0.p, g_1416ea0e0.p + g_1416ea0e0.n, e); if (!(g_1416ea0e0.cap & 0x8000000000000000ui64)) { sub_140175be0(g_1416ea0e0.p); g_1416ea0e0.p = 0; } }
