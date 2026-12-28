extern int sub_14019cd20(char *);
extern char * sub_1401983c0(char *);
extern void ** sub_14036fb10(void);
extern void sub_140372500(void *, char *);
extern char g_1414f87c0;

void sub_140282140(void)
{
    if (sub_14019cd20(&g_1414f87c0) && (sub_1401983c0(&g_1414f87c0)[24] & 4))
        sub_140372500(*sub_14036fb10(), &g_1414f87c0);
}
