typedef struct { char *p; long long n; } S;
extern S g_141427268;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc05a0(void);
void sub_14010d550(void)
{
    sub_140176e10(&g_141427268, 0);
    *g_141427268.p = 0;
    g_141427268.n = 0;
    atexit(sub_140fc05a0);
}
