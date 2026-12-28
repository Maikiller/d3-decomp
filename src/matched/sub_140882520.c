extern "C" void* g_141404480; extern "C" char g_1410ce4d0[]; extern "C" char g_1410ce4e8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140882520 : sub_1406fc190 { sub_140882520(); };
struct R { volatile int a[5]; };
sub_140882520::sub_140882520() : sub_1406fc190(g_1410ce4d0, 0x3a, R{{0x16,0x19,0x17,0x17,0x18}}.a, 0, 0x20, g_141404480, 0x8005, 0xc) { vp = g_1410ce4e8; }
