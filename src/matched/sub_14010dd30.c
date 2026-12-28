typedef struct { char *p; long long n; } S;
extern S g_1414277b0;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0940(void);
void sub_14010dd30(void)
{
    sub_140176e10(&g_1414277b0, 0);
    *g_1414277b0.p = 0;
    g_1414277b0.n = 0;
    atexit(sub_140fc0940);
}
