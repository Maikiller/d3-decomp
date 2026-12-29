static unsigned char has(unsigned value, unsigned bit) {
    return (value & (1u << bit)) != 0;
}
extern void sub_140af9710(int, int, void *), sub_140af9460(int, void *, void *);
extern void sub_140b04570(void *, void *);
extern char *g_1417a8fa0;
void sub_14087b610(char *p, void *out) {
    unsigned *flags = (unsigned *)(p + 0x10);
    if (*flags & 1) sub_140af9710(1, *(int *)(p + 0x18), out);
    if (has(*flags, 1)) sub_140af9710(2, *(int *)(p + 0x1c), out);
    if (has(*flags, 2)) {
        void *v = *(void **)(p + 0x20);
        sub_140af9460(3, v ? v : *(void **)(g_1417a8fa0 + 0x20), out);
    }
    char **u = (char **)(p + 8);
    if (*u && *(void **)(*u + 8)) sub_140b04570(u, out);
}
