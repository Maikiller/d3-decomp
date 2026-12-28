extern "C" void* g_1413efda0; extern "C" char g_14104cc10[]; extern "C" char g_14104d858[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1403a83f0 : sub_1406fc190 { sub_1403a83f0(); };
struct R { volatile int a[5]; };
sub_1403a83f0::sub_1403a83f0() : sub_1406fc190(g_14104cc10, 0x39, R{{0x19,0x1f,0x1f,0x1f,0x25}}.a, 0, 0x88, g_1413efda0, 0x2241, 0x400a) { vp = g_14104d858; }
