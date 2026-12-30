extern char g_1414e2f50[];
extern void *sub_140197cc0(char *);
extern int sub_140737010(void *);
extern int sub_1402689f0(void *);
int sub_1403e9180(void *p) {
    void *q = sub_140197cc0(g_1414e2f50);
    int x = sub_140737010(p);
    return x - sub_1402689f0(q) - 1;
}
