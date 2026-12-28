struct V { virtual ~V(); };
extern "C" void *g_141809b98;
extern "C" void sub_1409da110(char *p) {
    if (p != g_141809b98) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
