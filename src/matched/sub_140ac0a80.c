struct V { virtual ~V(); };
extern "C" V* g_14180ad30; extern "C" V* g_14180ad60; extern "C" void* g_14180ad38; extern "C" void sub_140175470(void*, unsigned __int64);
extern "C" void sub_140ac0a80() { if (g_14180ad30) delete g_14180ad30; if (g_14180ad60) delete g_14180ad60; sub_140175470(g_14180ad38, 0x10); }
