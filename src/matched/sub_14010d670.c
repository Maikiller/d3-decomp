typedef struct { char *p; long long n; } S;
extern S g_141427308;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0620(void);
void sub_14010d670(void)
{
    sub_140176e10(&g_141427308, 0);
    *g_141427308.p = 0;
    g_141427308.n = 0;
    atexit(sub_140fc0620);
}
