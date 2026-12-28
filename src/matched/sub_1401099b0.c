typedef struct { char *p; long long n; } S;
extern S g_141425868;
void sub_140176e10(S *, int);
void sub_140fbf420(void);
int sub_140c71174(void (*)(void));
void sub_1401099b0(void)
{
    sub_140176e10(&g_141425868, 0);
    *g_141425868.p = 0;
    g_141425868.n = 0;
    sub_140c71174(sub_140fbf420);
}
