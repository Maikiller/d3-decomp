extern "C" char *g_1418091b8;
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140af9710(int, unsigned, void *);
extern "C" void sub_140b04570(void *, void *);
static inline bool has(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1u << i)) != 0; }
extern "C" void sub_140999e90(char *p, void *out) {
    if (has(p, 0)) {
        void *m = *(void **)(p + 0x18);
        sub_140af9460(0x1, m ? m : *(void **)(g_1418091b8 + 0x18), out);
    }
    if (has(p, 1))
        sub_140af9710(0x3, *(unsigned *)(p + 0x28), out);
    if (has(p, 2)) {
        void *m = *(void **)(p + 0x20);
        sub_140af9460(0x5, m ? m : *(void **)(g_1418091b8 + 0x20), out);
    }
    char **md = (char **)(p + 0x8);
    if (*md && *(__int64 *)(*md + 0x8))
        sub_140b04570(md, out);
}
