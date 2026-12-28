extern "C" void* g_1413ffc30; extern "C" char g_1410a0ee8[]; extern "C" char g_1410a0f00[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14076f0a0 : sub_1406fc190 { sub_14076f0a0(); };
struct R { volatile int a[5]; };
sub_14076f0a0::sub_14076f0a0() : sub_1406fc190(g_1410a0ee8, 0x1, R{{0x11a,0x125,0x120,0x120,0x121}}.a, 0, 0x370, g_1413ffc30, 0x4641, 0x400e) { vp = g_1410a0f00; }
