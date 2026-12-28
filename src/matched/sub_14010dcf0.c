typedef struct { char *p; long long n; } S;
extern S g_141427780;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0920(void);
void sub_14010dcf0(void)
{
    sub_140176e10(&g_141427780, 0);
    *g_141427780.p = 0;
    g_141427780.n = 0;
    atexit(sub_140fc0920);
}
