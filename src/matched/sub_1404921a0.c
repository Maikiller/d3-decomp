extern char *g_1416c5f48;
void sub_140318330(int, int, int), sub_1404900f0(void);
void sub_1404921a0(void) {
    char *p = g_1416c5f48;
    if (p) {
        sub_140318330(*(int *)(p + 0x8), *(int *)(p + 0xc), *(int *)(p + 0x10));
        sub_1404900f0();
    }
}
