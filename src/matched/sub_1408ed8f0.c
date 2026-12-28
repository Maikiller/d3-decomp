struct V { virtual ~V(); };
extern "C" void *g_141804eb8;
extern "C" void sub_1408ed8f0(char *p) {
    if (p != g_141804eb8) {
        delete *(V **)(p + 0x28);
        delete *(V **)(p + 0x30);
        delete *(V **)(p + 0x38);
    }
}
