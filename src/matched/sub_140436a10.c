extern char *g_1416c5bd8;
void sub_140318330(int, int, int);
void sub_140436a50(void);
void sub_140436a10(void) {
    if (!g_1416c5bd8) return;
    char *p = *(char **)(g_1416c5bd8 + 0x38);
    if (p && *(int *)(p + 0x14)) {
        sub_140318330(*(int *)(p + 0x8), *(int *)(p + 0xc), -1);
        sub_140436a50();
    }
}
