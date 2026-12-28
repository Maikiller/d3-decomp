extern "C" void* g_141404050; extern "C" char g_1410cdc88[]; extern "C" char g_1410cdce0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14087ebb0 : sub_1406fc190 { sub_14087ebb0(); };
struct R { volatile int a[5]; };
sub_14087ebb0::sub_14087ebb0() : sub_1406fc190(g_1410cdc88, 0xc, R{{0x63,0x67,0x63,0x65,0x64}}.a, 0, 0x110, g_141404050, 0x4441, 0x400e) { vp = g_1410cdce0; }
