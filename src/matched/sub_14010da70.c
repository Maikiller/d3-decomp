typedef struct { char *p; long long n; } S;
extern S g_1414275a0;
void sub_140176e10(S *, int);
int atexit(void (*)(void));
void sub_140fc07e0(void);
void sub_14010da70(void)
{
    sub_140176e10(&g_1414275a0, 0);
    *g_1414275a0.p = 0;
    g_1414275a0.n = 0;
    atexit(sub_140fc07e0);
}
