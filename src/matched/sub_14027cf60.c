#define I(p,n) (*(int *)((char *)(p) + (n)))
extern char g_1414bade0[];
extern int sub_14019cd20(char *);
extern void sub_1401e1af0(char *,int);
extern char * sub_1401c4cc0(void);
void sub_14027cf60(void) {
    if (sub_14019cd20(g_1414bade0)) {
        sub_1401e1af0(g_1414bade0,0);
        char * p = sub_1401c4cc0();
        if (p) I(p,0xb350) = -1;
    }
}
