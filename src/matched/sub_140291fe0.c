extern void * sub_1401983c0(char *);
extern void sub_140292020(char *);
extern char g_1414e4a20;
extern char g_14166ea50;
extern char g_14166ec70;

void sub_140291fe0(void)
{
    void *p = sub_1401983c0(&g_1414e4a20);
    (*(void (***)(void *, int))p)[9](p, 0);
    sub_140292020(&g_14166ea50);
    sub_140292020(&g_14166ec70);
}
