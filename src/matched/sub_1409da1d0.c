struct V { virtual ~V(); };
extern "C" void *g_141809bb8;
extern "C" void sub_1409da1d0(char *p) {
    if (p != g_141809bb8) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
