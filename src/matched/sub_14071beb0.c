extern "C" void* g_1413fbd10; extern "C" char g_141088ed8[]; extern "C" char g_141088ef0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_14071beb0 : sub_1406fc190 { sub_14071beb0(); };
struct R { volatile int a[5]; };
sub_14071beb0::sub_14071beb0() : sub_1406fc190(g_141088ed8, 0x16, R{{0x55,0x5c,0x54,0x54,0x55}}.a, 0, 0x28, g_1413fbd10, 0x9441, 0x400e) { vp = g_141088ef0; }
