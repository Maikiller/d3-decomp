extern "C" void* g_1414048f8; extern "C" char g_1410cf6c8[]; extern "C" char g_1410cf6e0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1408881d0 : sub_1406fc190 { sub_1408881d0(); };
struct R { volatile int a[5]; };
sub_1408881d0::sub_1408881d0() : sub_1406fc190(g_1410cf6c8, 0xf, R{{0x21,0x24,0x22,0x22,0x23}}.a, 0, 0x20, g_1414048f8, 0x8005, 0xc) { vp = g_1410cf6e0; }
