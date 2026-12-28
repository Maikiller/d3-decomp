struct V { virtual ~V(); };
extern "C" void *g_1418088f0;
extern "C" void sub_140967bc0(char *p) {
    if (p != g_1418088f0) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x30);
    }
}
