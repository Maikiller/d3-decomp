extern char g_141643538[];
extern void sub_14028a210(void *);

void sub_1400468b0(void) {
    __int64 i = 0xb;
    char *p = g_141643538;
    do {
        sub_14028a210(p);
        p += 0x3f30;
    } while (--i);
}
