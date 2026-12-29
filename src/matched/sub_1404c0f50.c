extern void *g_1416c6108;
void sub_1404deb80(void *, void *);
void sub_1404c0f50(char *p) {
    void **field = (void **)(p + 0x338);
    if (*field) {
        sub_1404deb80(g_1416c6108, *field);
        *field = 0;
    }
}
