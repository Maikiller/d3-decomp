typedef struct { char *p; long long n; } S;
extern S g_1414272b8;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc05e0(void);
void sub_14010d5f0(void)
{
    sub_140176e10(&g_1414272b8, 0);
    *g_1414272b8.p = 0;
    g_1414272b8.n = 0;
    atexit(sub_140fc05e0);
}
