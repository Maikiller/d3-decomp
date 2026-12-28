struct V { virtual ~V(); };
extern "C" void *g_1418087e8;
extern "C" void sub_140961bb0(char *p) {
    if (p != g_1418087e8) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
