extern "C" void* g_1413f6310; extern "C" char g_1410637f0[]; extern "C" char g_141063808[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1405689a0 : sub_1406fc190 { sub_1405689a0(); };
struct R { volatile int a[5]; };
sub_1405689a0::sub_1405689a0() : sub_1406fc190(g_1410637f0, 0x24, R{{0x1a,0x1e,0x1e,0x1e,0x1f}}.a, 0, 0x20, g_1413f6310, 0x2005, 0x8) { vp = g_141063808; }
