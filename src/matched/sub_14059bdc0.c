extern "C" void* g_1413f76b8; extern "C" char g_141069318[]; extern "C" char g_141069328[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14059bdc0 : sub_1406fc190 { sub_14059bdc0(); };
struct R { volatile int a[5]; };
sub_14059bdc0::sub_14059bdc0() : sub_1406fc190(g_141069318, 0x3c, R{{0xf,0x12,0x10,0x10,0x11}}.a, 0, 0x68, g_1413f76b8, 0x2005, 0x8) { vp = g_141069328; }
