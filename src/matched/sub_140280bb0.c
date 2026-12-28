extern void sub_140287760(int, char *);
extern void sub_14019ef20(void);
extern void sub_14027f2f0(void);
extern void ** sub_14036fb10(void);
extern void sub_140432d70(void);
extern char g_140286b60;

void sub_140280bb0(void)
{
    void *p;
    sub_140287760(0, &g_140286b60);
    sub_14019ef20();
    sub_14027f2f0();
    p = sub_14036fb10()[4];
    if (!(*(int (***)(void *))p)[7](p))
        sub_140432d70();
}
