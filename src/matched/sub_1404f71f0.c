extern "C" void* g_1413f57f8; extern "C" char g_14105b890[]; extern "C" char g_14105b8a0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1404f71f0 : sub_1406fc190 { sub_1404f71f0(); };
struct R { volatile int a[5]; };
sub_1404f71f0::sub_1404f71f0() : sub_1406fc190(g_14105b890, 0x13, R{{0x32,0x39,0x47,0x48,0x4c}}.a, 0, 0xc8, g_1413f57f8, 0x2011, 0x9) { vp = g_14105b8a0; }
