struct V { virtual ~V(); };
extern "C" void *g_141809140;
extern "C" void sub_14099b4e0(char *p) {
    if (p != g_141809140) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
