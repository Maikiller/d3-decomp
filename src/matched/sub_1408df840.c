extern "C" void sub_140af92b0(int, int, void *);
extern "C" void sub_140af9710(int, unsigned, void *);
extern "C" void sub_140af93d0(int, void *, void *);
extern "C" void sub_140b04570(void *, void *);
static inline bool has(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1u << i)) != 0; }
extern "C" void sub_1408df840(char *p, void *out) {
    if (has(p, 0))
        sub_140af92b0(0x1, *(int *)(p + 0x18), out);
    if (has(p, 1))
        sub_140af9710(0x2, *(unsigned *)(p + 0x1c), out);
    if (has(p, 2))
        sub_140af93d0(0x3, *(void **)(p + 0x20), out);
    char **md = (char **)(p + 0x8);
    if (*md && *(__int64 *)(*md + 0x8))
        sub_140b04570(md, out);
}
