typedef struct { char *p; long long n; } S;
extern S g_141425b90;
void sub_140176e10(S *, int);
void sub_140fbf8d0(void);
int sub_140c71174(void (*)(void));
void sub_140109e60(void)
{
    sub_140176e10(&g_141425b90, 0);
    *g_141425b90.p = 0;
    g_141425b90.n = 0;
    sub_140c71174(sub_140fbf8d0);
}
