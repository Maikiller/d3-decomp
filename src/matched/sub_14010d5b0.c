typedef struct { char *p; long long n; } S;
extern S g_141427290;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc05c0(void);
void sub_14010d5b0(void)
{
    sub_140176e10(&g_141427290, 0);
    *g_141427290.p = 0;
    g_141427290.n = 0;
    atexit(sub_140fc05c0);
}
