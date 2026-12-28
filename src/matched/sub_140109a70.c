typedef struct { char *p; long long n; } S;
extern S g_1414258f0;
void sub_140176e10(S *, int);
void sub_140fbf480(void);
int sub_140c71174(void (*)(void));
void sub_140109a70(void)
{
    sub_140176e10(&g_1414258f0, 0);
    *g_1414258f0.p = 0;
    g_1414258f0.n = 0;
    sub_140c71174(sub_140fbf480);
}
