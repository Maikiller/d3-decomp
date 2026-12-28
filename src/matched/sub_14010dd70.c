typedef struct { char *p; long long n; } S;
extern S g_1414277e0;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0960(void);
void sub_14010dd70(void)
{
    sub_140176e10(&g_1414277e0, 0);
    *g_1414277e0.p = 0;
    g_1414277e0.n = 0;
    atexit(sub_140fc0960);
}
