extern "C" char *g_14180b048;
extern "C" void sub_140af9630(int, void *, void *);
extern "C" void sub_140af9260(int, int, void *);
inline bool has(char *p, unsigned bit) {
    return (*(unsigned *)(p + 0x10) & (1u << bit)) != 0;
}
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140b04570(void *, void *);

void sub_140b14a40(char *p, void *out) {
    if (has(p, 0))
        sub_140af9630(1, *(void **)(p + 0x18), out);
    if (has(p, 1))
        sub_140af9260(2, *(int *)(p + 0x28), out);
    if (has(p, 2)) {
        void *value = *(void **)(p + 0x20);
        sub_140af9460(3, value ? value : *(void **)(g_14180b048 + 0x20), out);
    }
    char *unknown = *(char **)(p + 0x8);
    if (unknown && *(__int64 *)(unknown + 0x8))
        sub_140b04570(p + 0x8, out);
}
