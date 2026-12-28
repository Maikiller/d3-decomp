extern "C" void* g_1413f6ff8; extern "C" char g_140fe6a08[]; extern "C" char g_1410653e0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140580380 : sub_1406fc190 { sub_140580380(); };
struct R { volatile int a[5]; };
sub_140580380::sub_140580380() : sub_1406fc190(g_140fe6a08, 0xe, R{{0x2f,0x3c,0x32,0x32,0x33}}.a, 0, 0x78, g_1413f6ff8, 0x2041, 0x400a) { vp = g_1410653e0; }
