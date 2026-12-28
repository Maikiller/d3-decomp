extern "C" void* g_1413f6f28; extern "C" char g_1410652c4[]; extern "C" char g_1410652d8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14057fff0 : sub_1406fc190 { sub_14057fff0(); };
struct R { volatile int a[5]; };
sub_14057fff0::sub_14057fff0() : sub_1406fc190(g_1410652c4, 0x17, R{{0x3a,0x3e,0x3c,0x3c,0x3d}}.a, 0, 0x5a0, g_1413f6f28, 0x2241, 0x400e) { vp = g_1410652d8; }
