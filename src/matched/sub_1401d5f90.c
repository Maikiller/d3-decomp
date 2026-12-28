typedef struct { int type; const char *text; } Default;
extern Default g_140fe72f0[];
extern int sub_1401d85f0(void *, int, char **);
extern int sub_1401d82e0(int, const char *);

int sub_1401d5f90(void *p, int i)
{
    Default *d = &g_140fe72f0[i];
    char *item;
    if (!sub_1401d85f0(p, i, &item)) return sub_1401d82e0(d->type, d->text);
    return *(int *)(item + 8);
}
