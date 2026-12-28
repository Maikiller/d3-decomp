struct V { virtual ~V(); };
extern "C" void *g_141808df8;
extern "C" void sub_140982cc0(char *p) {
    if (p != g_141808df8) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x40);
    }
}
