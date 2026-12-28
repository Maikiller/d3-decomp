extern "C" void* g_1414002f0; extern "C" char g_1410adf20[]; extern "C" char g_1410ae0e8[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_140780db0 : sub_1406fc190 { sub_140780db0(); };
struct R { volatile int a[5]; };
sub_140780db0::sub_140780db0() : sub_1406fc190(g_1410adf20, 0x15, R{{0xed,0x101,0x100,0x100,0x101}}.a, 0, 0x318, g_1414002f0, 0x5005, 0xc) { vp = g_1410ae0e8; }
