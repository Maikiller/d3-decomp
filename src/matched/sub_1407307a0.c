extern "C" void* g_1413fbf48; extern "C" char g_141098cec[]; extern "C" char g_141098d00[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1407307a0 : sub_1406fc190 { sub_1407307a0(); };
struct R { volatile int a[5]; };
sub_1407307a0::sub_1407307a0() : sub_1406fc190(g_141098cec, 0x21, R{{0xab,0xb5,0xb2,0xb3,0xb3}}.a, 0, 0x218, g_1413fbf48, 0x1, 0x840e) { vp = g_141098d00; }
