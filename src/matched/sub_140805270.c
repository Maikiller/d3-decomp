extern char *g_1417a3800;
extern void sub_140af9460(int, void *, void *);
extern void sub_140af9710(int, int, void *);
extern void sub_140b04570(void *, void *);
inline bool has(char *p, int bit) {
    return (*(unsigned *)(p + 0x10) & (1u << (bit % 32))) != 0;
}
void sub_140805270(char *p, void *out) {
    if (has(p, 0)) {
        void *v = *(void **)(p + 0x18) ? *(void **)(p + 0x18) : *(void **)(g_1417a3800 + 0x18);
        sub_140af9460(0x1, v, out);
    }
    if (has(p, 1)) {
        sub_140af9710(0x2, *(int *)(p + 0x20), out);
    }
    if (has(p, 2)) {
        sub_140af9710(0x3, *(int *)(p + 0x24), out);
    }
    char *extra = *(char **)(p + 0x8);
    if (extra && *(unsigned __int64 *)(extra + 0x8))
        sub_140b04570(p + 0x8, out);
}
