typedef struct { char *p; long long n; } S;
extern S g_141427330;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0640(void);
void sub_14010d710(void)
{
    sub_140176e10(&g_141427330, 0);
    *g_141427330.p = 0;
    g_141427330.n = 0;
    atexit(sub_140fc0640);
}
