extern "C" void* g_1413e2aa8; extern "C" char g_140fd8750[]; extern "C" char g_140fd8cf0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1401b9e10 : sub_1406fc190 { sub_1401b9e10(); };
struct R { volatile int a[5]; };
sub_1401b9e10::sub_1401b9e10() : sub_1406fc190(g_140fd8750, 0x25, R{{0x96,0xa0,0xc6,0xce,0xbb}}.a, 0, 0x128, g_1413e2aa8, 0x2011, 0x8) { vp = g_140fd8cf0; }
