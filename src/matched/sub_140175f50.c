extern "C" char *g_14146dcc0;
extern "C" unsigned char sub_140126430(void);
extern "C" __declspec(dllimport) void sub_140fc1598(unsigned, int, int, void *);
extern "C" void sub_140175f50(void) {
    if (!*(int *)(g_14146dcc0 + 0x14e4) && !sub_140126430()) {
        __try {
            sub_140fc1598(0xc0000025, 0, 0, 0);
        } __except (1) {
        }
    }
}
