typedef struct { char *p; long long n; } S;
extern S g_141426fc8;
void sub_140176e10(S *, int);
void sub_140fc03a0(void);
int sub_140c71174(void (*)(void));
void sub_14010d030(void)
{
    sub_140176e10(&g_141426fc8, 0);
    *g_141426fc8.p = 0;
    g_141426fc8.n = 0;
    sub_140c71174(sub_140fc03a0);
}
