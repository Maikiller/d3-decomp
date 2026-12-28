typedef struct { char *p; long long n; } S;
extern S g_141426ff0;
void sub_140176e10(S *, int);
void sub_140fc03c0(void);
int sub_140c71174(void (*)(void));
void sub_14010d0f0(void)
{
    sub_140176e10(&g_141426ff0, 0);
    *g_141426ff0.p = 0;
    g_141426ff0.n = 0;
    sub_140c71174(sub_140fc03c0);
}
