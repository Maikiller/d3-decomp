extern "C" void* g_1413f7a90; extern "C" char g_14106b9e0[]; extern "C" char g_14106b9f0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1405d0570 : sub_1406fc190 { sub_1405d0570(); };
struct R { volatile int a[5]; };
sub_1405d0570::sub_1405d0570() : sub_1406fc190(g_14106b9e0, 0x2b, R{{0x15,0x17,0x17,0x17,0x18}}.a, 0, 0x28, g_1413f7a90, 0x2005, 0x8) { vp = g_14106b9f0; }
