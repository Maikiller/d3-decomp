extern "C" void* g_1413f70e8; extern "C" char g_1410657e0[]; extern "C" char g_1410657f8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14058c8d0 : sub_1406fc190 { sub_14058c8d0(); };
struct R { volatile int a[5]; };
sub_14058c8d0::sub_14058c8d0() : sub_1406fc190(g_1410657e0, 0x1b, R{{0xb4,0xd5,0xc0,0xc0,0xd5}}.a, 0, 0x8f8, g_1413f70e8, 0x2041, 0x400a) { vp = g_1410657f8; }
