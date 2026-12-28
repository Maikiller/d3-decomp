struct V { virtual ~V(); };
extern "C" void *g_1417c40b8;
extern "C" void sub_14089a290(char *p) {
    if (p != g_1417c40b8) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
