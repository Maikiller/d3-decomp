typedef struct { char *p; long long n; } S;
extern S g_141427108;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc04a0(void);
void sub_14010d2f0(void)
{
    sub_140176e10(&g_141427108, 0);
    *g_141427108.p = 0;
    g_141427108.n = 0;
    atexit(sub_140fc04a0);
}
