struct V { virtual ~V(); };
extern "C" void *g_141808e18;
extern "C" void sub_140982c60(char *p) {
    if (p != g_141808e18) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
