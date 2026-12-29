extern "C" void sub_140af93d0(int, void *, void *);
extern "C" void sub_140af9140(int, void *, void *);
extern "C" void sub_140b04570(void *, void *);
static inline bool has(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1u << i)) != 0; }
extern "C" void sub_1408bb110(char *p, void *out) {
    if (has(p, 0))
        sub_140af93d0(0x1, *(void **)(p + 0x18), out);
    if (has(p, 1))
        sub_140af9140(0x2, *(void **)(p + 0x20), out);
    if (has(p, 2))
        sub_140af93d0(0x3, *(void **)(p + 0x28), out);
    char **md = (char **)(p + 0x8);
    if (*md && *(__int64 *)(*md + 0x8))
        sub_140b04570(md, out);
}
