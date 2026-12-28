extern "C" void* g_1413f5fd8; extern "C" char g_141063348[]; extern "C" char g_141063380[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1405675d0 : sub_1406fc190 { sub_1405675d0(); };
struct R { volatile int a[5]; };
sub_1405675d0::sub_1405675d0() : sub_1406fc190(g_141063348, 0x29, R{{0x29,0x2c,0x30,0x32,0x2e}}.a, 0, 0x40, g_1413f5fd8, 0x801, 0x400e) { vp = g_141063380; }
