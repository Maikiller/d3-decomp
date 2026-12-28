extern "C" void* g_141404698; extern "C" char g_1410cf0d0[]; extern "C" char g_1410cf0e8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140888040 : sub_1406fc190 { sub_140888040(); };
struct R { volatile int a[5]; };
sub_140888040::sub_140888040() : sub_1406fc190(g_1410cf0d0, 0x3d, R{{0x18,0x1b,0x19,0x19,0x1a}}.a, 0, 0x30, g_141404698, 0x1, 0x840e) { vp = g_1410cf0e8; }
