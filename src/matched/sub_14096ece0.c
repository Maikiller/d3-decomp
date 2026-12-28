struct V { virtual ~V(); };
extern "C" V* g_141808af8; extern "C" V* g_141808b20; extern "C" void* g_141808af0; extern "C" void sub_140175470(void*, unsigned __int64);
extern "C" void sub_14096ece0() { if (g_141808af8) delete g_141808af8; if (g_141808b20) delete g_141808b20; sub_140175470(g_141808af0, 0x10); }
