struct V { virtual ~V(); };
extern "C" void *g_141871f40;
extern "C" void sub_140ef3540(char *p) {
    if (p != g_141871f40) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
