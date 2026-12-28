typedef struct { char *p; long long n; } S;
extern S g_141426e08;
void sub_140176e10(S *, int);
void sub_140fc0270(void);
int sub_140c71174(void (*)(void));
void sub_14010cd50(void)
{
    sub_140176e10(&g_141426e08, 0);
    *g_141426e08.p = 0;
    g_141426e08.n = 0;
    sub_140c71174(sub_140fc0270);
}
