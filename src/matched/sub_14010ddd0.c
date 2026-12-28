typedef struct { char *p; long long n; } S;
extern S g_141427810;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0980(void);
void sub_14010ddd0(void)
{
    sub_140176e10(&g_141427810, 0);
    *g_141427810.p = 0;
    g_141427810.n = 0;
    atexit(sub_140fc0980);
}
