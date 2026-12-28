typedef struct { char *p; long long n; } S;
extern S g_141427660;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0860(void);
void sub_14010db70(void)
{
    sub_140176e10(&g_141427660, 0);
    *g_141427660.p = 0;
    g_141427660.n = 0;
    atexit(sub_140fc0860);
}
