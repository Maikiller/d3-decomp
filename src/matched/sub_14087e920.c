extern "C" void* g_141403cd0; extern "C" char g_1410982c8[]; extern "C" char g_1410cdb28[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14087e920 : sub_1406fc190 { sub_14087e920(); };
struct R { volatile int a[5]; };
sub_14087e920::sub_14087e920() : sub_1406fc190(g_1410982c8, 0x19, R{{0x5d4,0x5db,0x5da,0x5da,0x5db}}.a, 0, 0x548, g_141403cd0, 0x8641, 0x400e) { vp = g_1410cdb28; }
