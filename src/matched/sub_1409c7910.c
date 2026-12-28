struct V { virtual ~V(); };
extern "C" V* g_141809a20; extern "C" V* g_141809a50; extern "C" void* g_141809a28; extern "C" void sub_140175470(void*, unsigned __int64);
extern "C" void sub_1409c7910() { if (g_141809a20) delete g_141809a20; if (g_141809a50) delete g_141809a50; sub_140175470(g_141809a28, 0x10); }
