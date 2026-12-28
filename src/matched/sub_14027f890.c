extern void ** sub_14036fb10(void);
extern void sub_1401bd6d0(void *, int);
extern int * g_141643328;
extern int g_140fe5c04;

void sub_14027f890(void)
{
    if (g_141643328 && *g_141643328 != g_140fe5c04)
        sub_1401bd6d0(sub_14036fb10()[5], *g_141643328);
}
