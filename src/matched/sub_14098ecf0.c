extern "C" char *g_141808ef8;
extern "C" void *sub_1407839c0(int, void *, void *);
extern "C" void *sub_1407520c0(int, unsigned char, void *);
extern "C" void *sub_140b046f0(void *, void *);
static inline bool has(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1u << i)) != 0; }
extern "C" void *sub_14098ecf0(char *p, void *out) {
    if (has(p, 0)) {
        void *m = *(void **)(p + 0x18);
        out = sub_1407839c0(0x1, m ? m : *(void **)(g_141808ef8 + 0x18), out);
    }
    if (has(p, 1))
        out = sub_1407520c0(0x2, *(unsigned char *)(p + 0x20), out);
    char **md = (char **)(p + 0x8);
    if (*md && *(__int64 *)(*md + 0x8))
        return sub_140b046f0(md, out);
    return out;
}
