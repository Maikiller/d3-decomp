typedef struct { char *p; long long n; } S;
extern S g_141427720;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc08e0(void);
void sub_14010dc70(void)
{
    sub_140176e10(&g_141427720, 0);
    *g_141427720.p = 0;
    g_141427720.n = 0;
    atexit(sub_140fc08e0);
}
