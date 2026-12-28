typedef struct { char *p; long long n; } S;
extern S g_141425898;
void sub_140176e10(S *, int);
void sub_140fbf440(void);
int sub_140c71174(void (*)(void));
void sub_1401099f0(void)
{
    sub_140176e10(&g_141425898, 0);
    *g_141425898.p = 0;
    g_141425898.n = 0;
    sub_140c71174(sub_140fbf440);
}
