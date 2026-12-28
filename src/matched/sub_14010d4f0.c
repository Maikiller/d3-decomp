typedef struct { char *p; long long n; } S;
extern S g_141427220;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0580(void);
void sub_14010d4f0(void)
{
    sub_140176e10(&g_141427220, 0);
    *g_141427220.p = 0;
    g_141427220.n = 0;
    atexit(sub_140fc0580);
}
