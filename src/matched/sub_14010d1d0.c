typedef struct { char *p; long long n; } S;
extern S g_141427068;
void sub_140176e10(S *, int);
void sub_140fc0420(void);
int sub_140c71174(void (*)(void));
void sub_14010d1d0(void)
{
    sub_140176e10(&g_141427068, 0);
    *g_141427068.p = 0;
    g_141427068.n = 0;
    sub_140c71174(sub_140fc0420);
}
