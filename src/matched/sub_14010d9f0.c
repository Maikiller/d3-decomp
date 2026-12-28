typedef struct { char *p; long long n; } S;
extern S g_141427540;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc07a0(void);
void sub_14010d9f0(void)
{
    sub_140176e10(&g_141427540, 0);
    *g_141427540.p = 0;
    g_141427540.n = 0;
    atexit(sub_140fc07a0);
}
