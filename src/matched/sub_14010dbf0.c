typedef struct { char *p; long long n; } S;
extern S g_1414276c0;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc08a0(void);
void sub_14010dbf0(void)
{
    sub_140176e10(&g_1414276c0, 0);
    *g_1414276c0.p = 0;
    g_1414276c0.n = 0;
    atexit(sub_140fc08a0);
}
