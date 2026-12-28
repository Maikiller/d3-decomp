typedef struct { char *p; long long n; } S;
extern S g_1414271a8;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc0520(void);
void sub_14010d410(void)
{
    sub_140176e10(&g_1414271a8, 0);
    *g_1414271a8.p = 0;
    g_1414271a8.n = 0;
    atexit(sub_140fc0520);
}
