extern "C" void* g_1413f6110; extern "C" char g_140fe6954[]; extern "C" char g_1410636d0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140568670 : sub_1406fc190 { sub_140568670(); };
struct R { volatile int a[5]; };
sub_140568670::sub_140568670() : sub_1406fc190(g_140fe6954, 0x28, R{{0x43,0x4b,0x46,0x46,0x47}}.a, 0, 0xa8, g_1413f6110, 0x1, 0x40a) { vp = g_1410636d0; }
