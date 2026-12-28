typedef struct { char *p; long long n; } S;
extern S g_141425a38;
void sub_140176e10(S *, int);
void sub_140fbf620(void);
int sub_140c71174(void (*)(void));
void sub_140109cb0(void)
{
    sub_140176e10(&g_141425a38, 0);
    *g_141425a38.p = 0;
    g_141425a38.n = 0;
    sub_140c71174(sub_140fbf620);
}
