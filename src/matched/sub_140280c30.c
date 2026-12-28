extern void * sub_14019f5f0(void);
extern void sub_1401a38e0(void *, float);
extern void sub_140190270(void);
extern void * sub_1401983c0(char *);
extern float g_141643320;
extern char g_1414ee4d0;

void sub_140280c30(void)
{
    void *p;
    sub_1401a38e0(sub_14019f5f0(), g_141643320);
    sub_140190270();
    p = sub_1401983c0(&g_1414ee4d0);
    (*(void (***)(void *, int))p)[9](p, 0);
}
