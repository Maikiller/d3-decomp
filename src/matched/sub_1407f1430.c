extern unsigned g_141707b10;
extern char *(*g_140fc18f0)(unsigned);
extern void sub_140173530(void *);
extern void sub_1401756f0(void *, int);
void sub_1407f1430(void) {
    char *p = g_140fc18f0(g_141707b10);
    void **slot = (void **)(p + 0x30);
    if (*slot) {
        sub_140173530(*slot);
        sub_1401756f0(*slot, 0);
        *slot = 0;
    }
}
