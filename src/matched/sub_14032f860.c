extern int g_14166f040, g_14166f044, g_14166f048;
extern void sub_1406ea020(void *);
extern int sub_14032ce40(void *, void *);
extern void sub_14032cd20(void **, void **, int (*)(void *, void *));
void sub_14032f860(char *p, int *v)
{
    if (v) {
        g_14166f040 = v[0];
        g_14166f044 = v[1];
        g_14166f048 = v[2];
    } else {
        sub_1406ea020(&g_14166f040);
    }
    void **start = *(void ***)p;
    sub_14032cd20(start, start + *(__int64 *)(p + 8), sub_14032ce40);
    sub_1406ea020(&g_14166f040);
}
