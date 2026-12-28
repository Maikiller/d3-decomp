typedef struct { char *p; long long n; } S;
extern S g_1414259d8;
void sub_140176e10(S *, int);
void sub_140fbf5e0(void);
int sub_140c71174(void (*)(void));
void sub_140109c30(void)
{
    sub_140176e10(&g_1414259d8, 0);
    *g_1414259d8.p = 0;
    g_1414259d8.n = 0;
    sub_140c71174(sub_140fbf5e0);
}
