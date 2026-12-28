typedef struct { char *p; long long n; } S;
extern S g_141426de0;
void sub_140176e10(S *, int);
void sub_140fc0250(void);
int sub_140c71174(void (*)(void));
void sub_14010cd10(void)
{
    sub_140176e10(&g_141426de0, 0);
    *g_141426de0.p = 0;
    g_141426de0.n = 0;
    sub_140c71174(sub_140fc0250);
}
