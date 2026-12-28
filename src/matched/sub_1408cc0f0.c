extern "C" void* g_14140ac68; extern "C" char g_1410e08c0[]; extern "C" char g_1410e08e0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1408cc0f0 : sub_1406fc190 { sub_1408cc0f0(); };
struct R { volatile int a[5]; };
sub_1408cc0f0::sub_1408cc0f0() : sub_1406fc190(g_1410e08c0, 0xd, R{{0x27,0x29,0x29,0x29,0x2a}}.a, 0, 0x20, g_14140ac68, 0x5005, 0x4) { vp = g_1410e08e0; }
