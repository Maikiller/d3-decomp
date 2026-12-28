extern "C" void* g_1413e1ee8; extern "C" char g_140fd7930[]; extern "C" char g_140fd7948[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1401b3040 : sub_1406fc190 { sub_1401b3040(); };
struct R { volatile int a[5]; };
sub_1401b3040::sub_1401b3040() : sub_1406fc190(g_140fd7930, 0x2c, R{{0x2f,0x39,0x3d,0x42,0x42}}.a, 0, 0x270, g_1413e1ee8, 0x2001, 0x840a) { vp = g_140fd7948; }
