struct V { virtual ~V(); };
extern "C" void *g_1417f0030;
extern "C" void sub_1408bf8e0(char *p) {
    if (p != g_1417f0030) {
        delete *(V **)(p + 0x30);
        delete *(V **)(p + 0x38);
        delete *(V **)(p + 0x40);
    }
}
