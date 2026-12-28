extern "C" void* g_141404410; extern "C" char g_140fd2520[]; extern "C" char g_1410ce3d0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140881f20 : sub_1406fc190 { sub_140881f20(); };
struct R { volatile int a[5]; };
sub_140881f20::sub_140881f20() : sub_1406fc190(g_140fd2520, 0x3f, R{{0x14,0x1b,0x17,0x17,0x18}}.a, 0, 0x30, g_141404410, 0x4005, 0xc) { vp = g_1410ce3d0; }
