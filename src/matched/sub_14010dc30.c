typedef struct { char *p; long long n; } S;
extern S g_1414276f0;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc08c0(void);
void sub_14010dc30(void)
{
    sub_140176e10(&g_1414276f0, 0);
    *g_1414276f0.p = 0;
    g_1414276f0.n = 0;
    atexit(sub_140fc08c0);
}
