typedef struct { char *p; long long n; } S;
extern S g_141425b28;
void sub_140176e10(S *, int);
void sub_140fbf890(void);
int sub_140c71174(void (*)(void));
void sub_140109db0(void)
{
    sub_140176e10(&g_141425b28, 0);
    *g_141425b28.p = 0;
    g_141425b28.n = 0;
    sub_140c71174(sub_140fbf890);
}
