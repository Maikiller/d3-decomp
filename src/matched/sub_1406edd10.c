extern unsigned g_1416f52d0, g_1416f6598;
extern unsigned sub_14011fe70(void);
extern void sub_1401233b0(unsigned);
void sub_1406edd10(void) {
    unsigned limit = g_1416f52d0;
    if (limit) {
        unsigned elapsed = sub_14011fe70() - g_1416f6598;
        if (elapsed < limit) sub_1401233b0(limit - elapsed);
        g_1416f6598 = sub_14011fe70();
    }
}
