extern "C" void* g_141402b30; extern "C" char g_1410c4438[]; extern "C" char g_1410c4450[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14083d550 : sub_1406fc190 { sub_14083d550(); };
struct R { volatile int a[5]; };
sub_14083d550::sub_14083d550() : sub_1406fc190(g_1410c4438, 0x18, R{{0x73,0x76,0x77,0x77,0x78}}.a, 0, 0xc8, g_141402b30, 0x4041, 0x400e) { vp = g_1410c4450; }
