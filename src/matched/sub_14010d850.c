typedef struct { char *p; long long n; } S;
extern S g_141427420;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc06e0(void);
void sub_14010d850(void)
{
    sub_140176e10(&g_141427420, 0);
    *g_141427420.p = 0;
    g_141427420.n = 0;
    atexit(sub_140fc06e0);
}
