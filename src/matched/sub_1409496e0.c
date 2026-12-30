extern "C" char *g_141808220;
extern "C" void sub_140af9710(int, int, void *);
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140af9030(int, unsigned char, void *);
extern "C" void sub_140af93d0(int, void *, void *);
extern "C" void sub_140af92b0(int, int, void *);
extern "C" void sub_140b04570(void *, void *);
inline bool has(char *p, unsigned bit) {
    return (*(unsigned *)(p + 0x10) & (1u << bit)) != 0;
}
void sub_1409496e0(char *p, void *out) {
    if (has(p, 0))
        sub_140af9710(3, *(int *)(p + 0x20), out);
    if (has(p, 1)) {
        void *value = *(void **)(p + 0x18);
        sub_140af9460(4, value ? value : *(void **)(g_141808220 + 0x18), out);
    }
    if (has(p, 2))
        sub_140af9030(5, *(unsigned char *)(p + 0x24), out);
    if (has(p, 3))
        sub_140af9030(6, *(unsigned char *)(p + 0x25), out);
    if (has(p, 4))
        sub_140af9030(7, *(unsigned char *)(p + 0x26), out);
    if (has(p, 5))
        sub_140af93d0(8, *(void **)(p + 0x28), out);
    if (has(p, 6)) {
        void *value = *(void **)(p + 0x30);
        sub_140af9460(9, value ? value : *(void **)(g_141808220 + 0x30), out);
    }
    if (has(p, 7))
        sub_140af92b0(0xa, *(int *)(p + 0x38), out);
    if (has(p, 8))
        sub_140af9030(0xb, *(unsigned char *)(p + 0x27), out);
    char *unknown = *(char **)(p + 0x8);
    if (unknown && *(__int64 *)(unknown + 0x8))
        sub_140b04570(p + 0x8, out);
}
