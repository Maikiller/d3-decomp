extern char g_1414c1500, g_1414c1920;
void *sub_1401983d0(char *);
void sub_14050fb30(void *);
char **sub_1401983c0(char *);
void sub_1403f0910(int);
void sub_1403eef80(void) {
    sub_14050fb30(sub_1401983d0(&g_1414c1500));
    char **p = sub_1401983c0(&g_1414c1920);
    (*(void (**)(void *, int))(*p + 0x48))(p, 0);
    sub_1403f0910(1);
}
