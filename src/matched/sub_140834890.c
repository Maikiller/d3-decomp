extern "C" void* g_1414026c8; extern "C" char g_1410c3d60[]; extern "C" char g_1410c3d70[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140834890 : sub_1406fc190 { sub_140834890(); };
struct R { volatile int a[5]; };
sub_140834890::sub_140834890() : sub_1406fc190(g_1410c3d60, 0x8, R{{0x18,0x1c,0x1b,0x1b,0x1c}}.a, 0, 0x1e0, g_1414026c8, 0x4043, 0xe) { vp = g_1410c3d70; }
