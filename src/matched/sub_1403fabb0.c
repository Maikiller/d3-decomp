extern char g_1414ca770[];
extern char *sub_140197e70(void *);
extern unsigned g_141707b10;
extern char ***(*g_140fc18f0)(unsigned);
extern void *sub_1401c47b0(void *, int);
extern void sub_1403fb610(void);
static __inline void *find(int id) {
    void **q;
    if (id == -1)
        return 0;
    q = *(void ***)(**g_140fc18f0(g_141707b10) + 0x198);
    if (!q)
        return 0;
    return sub_1401c47b0(*q, id);
}
void *sub_1403fabb0(void) {
    char *s = sub_140197e70(g_1414ca770);
    void *r = find(*(int *)(s + 0xf68));
    if (!r && *(int *)(s + 0xf68) != -1)
        sub_1403fb610();
    return r;
}
