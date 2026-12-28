typedef struct { char *p; long long n; } S;
extern S g_141427390;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0680(void);
void sub_14010d790(void)
{
    sub_140176e10(&g_141427390, 0);
    *g_141427390.p = 0;
    g_141427390.n = 0;
    atexit(sub_140fc0680);
}
