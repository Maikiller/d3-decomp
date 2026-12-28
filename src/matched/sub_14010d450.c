typedef struct { char *p; long long n; } S;
extern S g_1414271d0;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0540(void);
void sub_14010d450(void)
{
    sub_140176e10(&g_1414271d0, 0);
    *g_1414271d0.p = 0;
    g_1414271d0.n = 0;
    atexit(sub_140fc0540);
}
