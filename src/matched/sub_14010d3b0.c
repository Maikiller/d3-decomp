typedef struct { char *p; long long n; } S;
extern S g_141427180;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0500(void);
void sub_14010d3b0(void)
{
    sub_140176e10(&g_141427180, 0);
    *g_141427180.p = 0;
    g_141427180.n = 0;
    atexit(sub_140fc0500);
}
