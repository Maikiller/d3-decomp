typedef struct { char *p; long long n; } S;
extern S g_141427630;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0840(void);
void sub_14010db30(void)
{
    sub_140176e10(&g_141427630, 0);
    *g_141427630.p = 0;
    g_141427630.n = 0;
    atexit(sub_140fc0840);
}
