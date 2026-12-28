typedef struct { char *p; long long n; } S;
extern S g_141427130;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc04c0(void);
void sub_14010d330(void)
{
    sub_140176e10(&g_141427130, 0);
    *g_141427130.p = 0;
    g_141427130.n = 0;
    atexit(sub_140fc04c0);
}
