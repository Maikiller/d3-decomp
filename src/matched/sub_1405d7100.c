extern "C" void* g_1413f7cb0; extern "C" char g_14105a808[]; extern "C" char g_14106c108[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1405d7100 : sub_1406fc190 { sub_1405d7100(); };
struct R { volatile int a[5]; };
sub_1405d7100::sub_1405d7100() : sub_1406fc190(g_14105a808, 0x2d, R{{0x27,0x2d,0x2c,0x2c,0x2d}}.a, 0, 0x158, g_1413f7cb0, 0x2241, 0x400a) { vp = g_14106c108; }
