typedef struct { char *p; long long n; } S;
extern S g_141427090;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0440(void);
void sub_14010d230(void)
{
    sub_140176e10(&g_141427090, 0);
    *g_141427090.p = 0;
    g_141427090.n = 0;
    atexit(sub_140fc0440);
}
