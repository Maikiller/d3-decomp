typedef struct { char *p; long long n; } S;
extern S g_141427600;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0820(void);
void sub_14010daf0(void)
{
    sub_140176e10(&g_141427600, 0);
    *g_141427600.p = 0;
    g_141427600.n = 0;
    atexit(sub_140fc0820);
}
