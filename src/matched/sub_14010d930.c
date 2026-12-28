typedef struct { char *p; long long n; } S;
extern S g_1414274b0;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0740(void);
void sub_14010d930(void)
{
    sub_140176e10(&g_1414274b0, 0);
    *g_1414274b0.p = 0;
    g_1414274b0.n = 0;
    atexit(sub_140fc0740);
}
