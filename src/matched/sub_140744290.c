extern "C" void* g_1413fdc58; extern "C" char g_140fe68a8[]; extern "C" char g_14109bdf8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140744290 : sub_1406fc190 { sub_140744290(); };
struct R { volatile int a[5]; };
sub_140744290::sub_140744290() : sub_1406fc190(g_140fe68a8, 0x14, R{{0x9a5,0x9a8,0x9a2,0x9a2,0x9a3}}.a, 0, 0x238, g_1413fdc58, 0x9005, 0xd) { vp = g_14109bdf8; }
