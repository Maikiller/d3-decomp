struct V { virtual ~V(); };
extern "C" void *g_1418726b0;
extern "C" void sub_140f1d1c0(char *p) {
    if (p != g_1418726b0) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
