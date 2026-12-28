typedef struct { char *p; long long n; } S;
extern S g_1414270b8;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0460(void);
void sub_14010d270(void)
{
    sub_140176e10(&g_1414270b8, 0);
    *g_1414270b8.p = 0;
    g_1414270b8.n = 0;
    atexit(sub_140fc0460);
}
