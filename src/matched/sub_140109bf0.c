typedef struct { char *p; long long n; } S;
extern S g_1414259a8;
void sub_140176e10(S *, int);
void sub_140fbf5c0(void);
int sub_140c71174(void (*)(void));
void sub_140109bf0(void)
{
    sub_140176e10(&g_1414259a8, 0);
    *g_1414259a8.p = 0;
    g_1414259a8.n = 0;
    sub_140c71174(sub_140fbf5c0);
}
