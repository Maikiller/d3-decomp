extern int sub_140af83c0(unsigned);
extern int sub_140b01e10(void *);
static __inline _Bool has(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1u << i)) != 0; }
int sub_14099def0(char *p) {
    int total = 0;
    unsigned bits = *(unsigned *)(p + 0x10);
    char **md;
    if (bits & 0xff) {
        if (bits & 0x1) {
            unsigned v = *(unsigned *)(p + 0x18);
            total = 1 + (v < 0x80 ? 1 : sub_140af83c0(v));
        }
        if (has(p, 1))
            total += 5;
    }
    md = (char **)(p + 0x8);
    if (*md && *(__int64 *)(*md + 0x8))
        total += sub_140b01e10(md);
    *(int *)(p + 0x14) = total;
    return total;
}
