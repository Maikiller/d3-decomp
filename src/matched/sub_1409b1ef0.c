extern char *sub_14072d460(int, void *, char *);
extern char *sub_14072d4e0(int, void *, char *);
extern char *sub_140b046f0(void *, char *);
inline bool has(char *p, int bit) {
    return (*(unsigned *)(p + 0x10) & (1u << (bit % 32))) != 0;
}
char *sub_1409b1ef0(char *p, char *out) {
    if (has(p, 0)) {
        out = sub_14072d460(0x1, *(void **)(p + 0x18), out);
    }
    if (has(p, 1)) {
        out = sub_14072d460(0x2, *(void **)(p + 0x20), out);
    }
    if (has(p, 2)) {
        out = sub_14072d4e0(0x3, *(void **)(p + 0x28), out);
    }
    char *extra = *(char **)(p + 0x8);
    if (extra && *(unsigned __int64 *)(extra + 0x8))
        return sub_140b046f0(p + 0x8, out);
    return out;
}
