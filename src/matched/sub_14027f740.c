extern int sub_14019cd20(char *);
extern char * sub_1401983c0(char *);
extern void * sub_1401ba3b0(void);
extern void sub_1402a86d0(void *);
extern void sub_1403d97f0(int);
extern char g_1414e64f0;

void sub_14027f740(void)
{
    if (sub_14019cd20(&g_1414e64f0) && (sub_1401983c0(&g_1414e64f0)[24] & 4)) {
        sub_1402a86d0(sub_1401ba3b0());
        sub_1403d97f0(1);
    }
}
