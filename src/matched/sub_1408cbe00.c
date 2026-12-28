extern "C" void* g_14140aa48; extern "C" char g_1410e0598[]; extern "C" char g_1410e05b0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1408cbe00 : sub_1406fc190 { sub_1408cbe00(); };
struct R { volatile int a[5]; };
sub_1408cbe00::sub_1408cbe00() : sub_1406fc190(g_1410e0598, 0x34, R{{0x39,0x3c,0x3a,0x3a,0x3b}}.a, 0, 0x38, g_14140aa48, 0x9241, 0x4006) { vp = g_1410e05b0; }
