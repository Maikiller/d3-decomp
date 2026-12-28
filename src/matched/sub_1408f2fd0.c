struct V { virtual ~V(); };
extern "C" void *g_141804fd8;
extern "C" void sub_1408f2fd0(char *p) {
    if (p != g_141804fd8) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
