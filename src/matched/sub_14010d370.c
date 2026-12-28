typedef struct { char *p; long long n; } S;
extern S g_141427158;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc04e0(void);
void sub_14010d370(void)
{
    sub_140176e10(&g_141427158, 0);
    *g_141427158.p = 0;
    g_141427158.n = 0;
    atexit(sub_140fc04e0);
}
