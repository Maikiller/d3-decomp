extern void *g_1416efe30;
unsigned char sub_14058f170(void); void sub_14058faf0(void);
void sub_14058f1b0(void*, int, void*, void*, unsigned char*);
unsigned char sub_1405d7cf0(void *a, int b, void *c, void *d) {
    unsigned char r;
    if (!sub_14058f170()) return 0;
    if (b == 2) sub_14058faf0();
    r = 0;
    if (sub_14058f170()) sub_14058f1b0(g_1416efe30, b, c, &d, &r);
    return r;
}
