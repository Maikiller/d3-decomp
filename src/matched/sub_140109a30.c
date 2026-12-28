typedef struct { char *p; long long n; } S;
extern S g_1414258c8;
void sub_140176e10(S *, int);
void sub_140fbf460(void);
int sub_140c71174(void (*)(void));
void sub_140109a30(void)
{
    sub_140176e10(&g_1414258c8, 0);
    *g_1414258c8.p = 0;
    g_1414258c8.n = 0;
    sub_140c71174(sub_140fbf460);
}
