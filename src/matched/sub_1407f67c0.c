extern "C" void* g_1414021a0; extern "C" char g_1410bc2d4[]; extern "C" char g_1410bc2e8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1407f67c0 : sub_1406fc190 { sub_1407f67c0(); };
struct R { volatile int a[5]; };
sub_1407f67c0::sub_1407f67c0() : sub_1406fc190(g_1410bc2d4, 0x31, R{{0x23,0x26,0x24,0x24,0x25}}.a, 0, 0x48, g_1414021a0, 0x4005, 0xc) { vp = g_1410bc2e8; }
