extern void ** sub_1401ba3b0(void);
extern void sub_1401ba4e0(char *, void *, void **);
extern void sub_14028f860(void);
extern char * g_14166ea48;

void sub_14028f8b0(void)
{
    void **p = sub_1401ba3b0();
    if (g_14166ea48 + 0x638 != (char *)p)
        sub_1401ba4e0(g_14166ea48 + 0x638, *p, p + 1);
    *(int *)(g_14166ea48 + 0xb88) = 0;
    sub_14028f860();
}
