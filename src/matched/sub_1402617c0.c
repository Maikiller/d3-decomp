extern int sub_14019cd20(char *);
extern char * sub_140197d90(char *);
extern int sub_140261690(void);
extern char g_1414e64f0;

int sub_1402617c0(void)
{
    if (sub_14019cd20(&g_1414e64f0) && (sub_140197d90(&g_1414e64f0)[24] & 4))
        return 0;
    return sub_140261690();
}
