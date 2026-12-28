extern "C" void* g_1413f7578; extern "C" char g_141069208[]; extern "C" char g_141069218[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14059bad0 : sub_1406fc190 { sub_14059bad0(); };
struct R { volatile int a[5]; };
sub_14059bad0::sub_14059bad0() : sub_1406fc190(g_141069208, 0x3e, R{{0x12,0x16,0x15,0x15,0x16}}.a, 0, 0x50, g_1413f7578, 0x1, 0x40a) { vp = g_141069218; }
