struct V { virtual ~V(); };
extern "C" void *g_14178f5d0;
extern "C" void sub_1407c3900(char *p) {
    if (p != g_14178f5d0) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
