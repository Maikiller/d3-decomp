extern "C" void* g_141403528; extern "C" char g_1410a4f44[]; extern "C" char g_1410ccce8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14087d460 : sub_1406fc190 { sub_14087d460(); };
struct R { volatile int a[5]; };
sub_14087d460::sub_14087d460() : sub_1406fc190(g_1410a4f44, 0x38, R{{0x2a,0x2e,0x2d,0x2d,0x2e}}.a, 0, 0x1060, g_141403528, 0x4005, 0xc) { vp = g_1410ccce8; }
