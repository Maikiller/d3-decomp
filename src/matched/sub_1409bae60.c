struct V { virtual ~V(); };
extern "C" void *g_141809708;
extern "C" void sub_1409bae60(char *p) {
    if (p != g_141809708) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x30);
    }
}
