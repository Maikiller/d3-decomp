extern "C" void* g_1413f98b8; extern "C" char g_14107c1d8[]; extern "C" char g_14107c1f0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1407009d0 : sub_1406fc190 { sub_1407009d0(); };
struct R { volatile int a[5]; };
sub_1407009d0::sub_1407009d0() : sub_1406fc190(g_14107c1d8, 0x2a, R{{0x2d,0x2f,0x31,0x31,0x32}}.a, 0, 0x28, g_1413f98b8, 0x4441, 0x400e) { vp = g_14107c1f0; }
