typedef struct { int type; const char *text; } Default;
extern Default g_140fe72f0[];
extern int sub_1401d8350(void *, int, char **);

const char *sub_1401d5ef0(void *p, int i)
{
    char *item;
    if (!sub_1401d8350(p, i, &item)) return g_140fe72f0[i].text;
    return item + 8;
}
