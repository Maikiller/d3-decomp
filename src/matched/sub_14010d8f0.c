typedef struct { char *p; long long n; } S;
extern S g_141427480;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0720(void);
void sub_14010d8f0(void)
{
    sub_140176e10(&g_141427480, 0);
    *g_141427480.p = 0;
    g_141427480.n = 0;
    atexit(sub_140fc0720);
}
