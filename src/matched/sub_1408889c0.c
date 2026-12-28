extern "C" void* g_141404c50; extern "C" char g_1410cfa30[]; extern "C" char g_1410cfa40[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1408889c0 : sub_1406fc190 { sub_1408889c0(); };
struct R { volatile int a[5]; };
sub_1408889c0::sub_1408889c0() : sub_1406fc190(g_1410cfa30, 0x6, R{{0x76,0x80,0x80,0x82,0x81}}.a, 0, 0x38, g_141404c50, 0x401, 0x844e) { vp = g_1410cfa40; }
