typedef struct { char *p; long long n; } S;
extern S g_141425978;
void sub_140176e10(S *, int);
void sub_140fbf5a0(void);
int sub_140c71174(void (*)(void));
void sub_140109bb0(void)
{
    sub_140176e10(&g_141425978, 0);
    *g_141425978.p = 0;
    g_141425978.n = 0;
    sub_140c71174(sub_140fbf5a0);
}
