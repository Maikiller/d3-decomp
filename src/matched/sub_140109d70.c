typedef struct { char *p; long long n; } S;
extern S g_141425af8;
void sub_140176e10(S *, int);
void sub_140fbf870(void);
int sub_140c71174(void (*)(void));
void sub_140109d70(void)
{
    sub_140176e10(&g_141425af8, 0);
    *g_141425af8.p = 0;
    g_141425af8.n = 0;
    sub_140c71174(sub_140fbf870);
}
