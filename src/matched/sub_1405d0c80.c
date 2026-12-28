extern "C" void* g_1413f7b00; extern "C" char g_14106bc08[]; extern "C" char g_14106bc20[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1405d0c80 : sub_1406fc190 { sub_1405d0c80(); };
struct R { volatile int a[5]; };
sub_1405d0c80::sub_1405d0c80() : sub_1406fc190(g_14106bc08, 0x5, R{{0x14,0x17,0x15,0x15,0x16}}.a, 0, 0x9c, g_1413f7b00, 0x2005, 0x8) { vp = g_14106bc20; }
