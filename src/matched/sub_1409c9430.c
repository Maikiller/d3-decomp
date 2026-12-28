struct V { virtual ~V(); };
extern "C" V* g_141809a68; extern "C" V* g_141809a98; extern "C" void* g_141809a70; extern "C" void sub_140175470(void*, unsigned __int64);
extern "C" void sub_1409c9430() { if (g_141809a68) delete g_141809a68; if (g_141809a98) delete g_141809a98; sub_140175470(g_141809a70, 0x10); }
