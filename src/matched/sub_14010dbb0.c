typedef struct { char *p; long long n; } S;
extern S g_141427690;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0880(void);
void sub_14010dbb0(void)
{
    sub_140176e10(&g_141427690, 0);
    *g_141427690.p = 0;
    g_141427690.n = 0;
    atexit(sub_140fc0880);
}
