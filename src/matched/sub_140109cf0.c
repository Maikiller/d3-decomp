typedef struct { char *p; long long n; } S;
extern S g_141425a68;
void sub_140176e10(S *, int);
void sub_140fbf830(void);
int sub_140c71174(void (*)(void));
void sub_140109cf0(void)
{
    sub_140176e10(&g_141425a68, 0);
    *g_141425a68.p = 0;
    g_141425a68.n = 0;
    sub_140c71174(sub_140fbf830);
}
