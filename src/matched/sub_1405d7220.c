extern "C" void* g_1413f7d20; extern "C" char g_140fe6970[]; extern "C" char g_14106c200[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1405d7220 : sub_1406fc190 { sub_1405d7220(); };
struct R { volatile int a[5]; };
sub_1405d7220::sub_1405d7220() : sub_1406fc190(g_140fe6970, 0x20, R{{0x4d,0x56,0x56,0x56,0x57}}.a, 0, 0x460, g_1413f7d20, 0x2241, 0x400a) { vp = g_14106c200; }
