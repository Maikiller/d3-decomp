typedef struct { char *p; long long n; } S;
extern S g_141425808;
void sub_140176e10(S *, int);
void sub_140fbf3e0(void);
int sub_140c71174(void (*)(void));
void sub_140109930(void)
{
    sub_140176e10(&g_141425808, 0);
    *g_141425808.p = 0;
    g_141425808.n = 0;
    sub_140c71174(sub_140fbf3e0);
}
