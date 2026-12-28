typedef struct { char *p; long long n; } S;
extern S g_141427570;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc07c0(void);
void sub_14010da30(void)
{
    sub_140176e10(&g_141427570, 0);
    *g_141427570.p = 0;
    g_141427570.n = 0;
    atexit(sub_140fc07c0);
}
