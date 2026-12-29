inline bool has(char *p, int bit) { return (*(unsigned *)(p + 0x10) & (1u << bit)) != 0; }
extern int sub_140af8400(void *);
extern int sub_140b01e10(void *);
int sub_14089c290(char *p)
{
    int n = 0;
    if (*(unsigned *)(p + 0x10) & 0xff) {
        if (has(p, 0)) n += 5;
        if (has(p, 1)) n += 1 + sub_140af8400(*(void **)(p + 0x18));
    }
    char *extra = *(char **)(p + 8);
    if (extra && *(__int64 *)(extra + 8)) n += sub_140b01e10(p + 8);
    *(int *)(p + 0x14) = n;
    return n;
}
