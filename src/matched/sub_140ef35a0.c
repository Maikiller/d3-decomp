struct V { virtual ~V(); };
extern "C" void *g_141871f48;
extern "C" void sub_140ef35a0(char *p) {
    if (p != g_141871f48) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
