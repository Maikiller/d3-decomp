extern "C" void* g_1413f7bd0; extern "C" char g_14105a540[]; extern "C" char g_14106bd18[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1405d0d80 : sub_1406fc190 { sub_1405d0d80(); };
struct R { volatile int a[5]; };
sub_1405d0d80::sub_1405d0d80() : sub_1406fc190(g_14105a540, 0x11, R{{0x1d,0x21,0x1e,0x1e,0x1f}}.a, 0, 0x40, g_1413f7bd0, 0x2005, 0x8) { vp = g_14106bd18; }
