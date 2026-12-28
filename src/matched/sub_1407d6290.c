extern "C" void* g_141400a78; extern "C" char g_14107ad3c[]; extern "C" char g_1410ba6c0[];
struct sub_1406fc190 { void* vp; sub_1406fc190(const char*, int, const volatile int*, int, int, void*, int, int); ~sub_1406fc190(); };
struct __declspec(novtable) sub_1407d6290 : sub_1406fc190 { sub_1407d6290(); };
struct R { volatile int a[5]; };
sub_1407d6290::sub_1407d6290() : sub_1406fc190(g_14107ad3c, 0x30, R{{0xfa,0x102,0xfc,0xfc,0xfd}}.a, 0, 0xb8, g_141400a78, 0x5041, 0x400e) { vp = g_1410ba6c0; }
