typedef struct { char *p; long long n; } S;
extern S g_141427750;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0900(void);
void sub_14010dcb0(void)
{
    sub_140176e10(&g_141427750, 0);
    *g_141427750.p = 0;
    g_141427750.n = 0;
    atexit(sub_140fc0900);
}
