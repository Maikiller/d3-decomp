typedef struct { char *p; long long n; } S;
extern S g_141427018;
void sub_140176e10(S *, int);
void sub_140fc03e0(void);
int sub_140c71174(void (*)(void));
void sub_14010d130(void)
{
    sub_140176e10(&g_141427018, 0);
    *g_141427018.p = 0;
    g_141427018.n = 0;
    sub_140c71174(sub_140fc03e0);
}
