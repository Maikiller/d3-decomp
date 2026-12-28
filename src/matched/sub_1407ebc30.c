extern "C" void* g_141401ad0; extern "C" char g_14108c58c[]; extern "C" char g_1410bb2c0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1407ebc30 : sub_1406fc190 { sub_1407ebc30(); };
struct R { volatile int a[5]; };
sub_1407ebc30::sub_1407ebc30() : sub_1406fc190(g_14108c58c, 0x1d, R{{0x6b0,0x6b9,0x6be,0x6c0,0x6bf}}.a, 0, 0x460, g_141401ad0, 0x5441, 0x400e) { vp = g_1410bb2c0; }
