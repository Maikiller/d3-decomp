extern "C" void* g_1413eaeb8; extern "C" char g_140fe6a2c[]; extern "C" char g_140fe86b8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1401d38b0 : sub_1406fc190 { sub_1401d38b0(); };
struct R { volatile int a[5]; };
sub_1401d38b0::sub_1401d38b0() : sub_1406fc190(g_140fe6a2c, 0x2e, R{{0x1d7,0x1da,0x1df,0x1df,0x1e0}}.a, 0, 0xb8, g_1413eaeb8, 0x2041, 0x400a) { vp = g_140fe86b8; }
