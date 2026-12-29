extern "C" char *g_141871df0;
inline bool has(char *p, unsigned bit) {
    return (*(unsigned *)(p + 0x10) & (1u << bit)) != 0;
}
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140b04570(void *, void *);

void sub_140eebc90(char *p, void *out) {
    if (has(p, 0)) {
        void *value = *(void **)(p + 0x18);
        sub_140af9460(1, value ? value : *(void **)(g_141871df0 + 0x18), out);
    }
    if (has(p, 1)) {
        void *value = *(void **)(p + 0x20);
        sub_140af9460(2, value ? value : *(void **)(g_141871df0 + 0x20), out);
    }
    if (has(p, 2)) {
        void *value = *(void **)(p + 0x28);
        sub_140af9460(3, value ? value : *(void **)(g_141871df0 + 0x28), out);
    }
    if (has(p, 3)) {
        void *value = *(void **)(p + 0x30);
        sub_140af9460(100, value ? value : *(void **)(g_141871df0 + 0x30), out);
    }
    char *unknown = *(char **)(p + 0x8);
    if (unknown && *(__int64 *)(unknown + 0x8))
        sub_140b04570(p + 0x8, out);
}
