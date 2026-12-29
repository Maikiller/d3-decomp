extern unsigned *g_141470d80;
extern void sub_14018da40(void **, int *);
int sub_14018dad0(void) {
    int found;
    void *item;
    sub_14018da40(&item, &found);
    if (found) return !(*g_141470d80 & 4);
    return 0;
}
