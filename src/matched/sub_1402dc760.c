extern void *sub_14017dce0(char *);
extern int (*g_140fc2640)(void *, void *);
static __forceinline int compare(void *right, void *left) {
    return g_140fc2640(left, right);
}
int sub_1402dc760(char *p, char *q) {
    void *right = sub_14017dce0(q + 0x18);
    return compare(right, sub_14017dce0(p + 0x18));
}
