extern void *g_141872218;
extern char *sub_14092f2b0(int, void *, char *);
extern char *sub_14092f2b0(int, void *, char *);
extern char *sub_14072d460(int, void *, char *);
extern char *sub_140b046f0(void *, char *);

inline bool bit(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1 << i)) != 0; }
char *sub_140f0ada0(char *p, char *out) {
    if (*(unsigned *)((char *)p + 0x10) & 1) {
        void *value = *(void **)((char *)p + 0x18);
        if (!value)
            value = *(void **)((char *)g_141872218 + 0x18);
        out = sub_14092f2b0(1, value, out);
    }
    if (bit(p, 1))
        out = sub_14092f2b0(0x2, *(void **)((char *)p + 0x20) ? *(void **)((char *)p + 0x20) : *(void **)((char *)g_141872218 + 0x20), out);
    if (bit(p, 2))
        out = sub_14072d460(0x3, *(void **)((char *)p + 0x28), out);
    char **slot = (char **)(p + 0x8);
    char *extra = *slot;
    if (extra && *(__int64 *)(extra + 0x8) != 0)
        return sub_140b046f0(slot, out);
    return out;
}
