typedef struct { char *p; long long n; } S;
extern S g_141427510;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0780(void);
void sub_14010d9b0(void)
{
    sub_140176e10(&g_141427510, 0);
    *g_141427510.p = 0;
    g_141427510.n = 0;
    atexit(sub_140fc0780);
}
