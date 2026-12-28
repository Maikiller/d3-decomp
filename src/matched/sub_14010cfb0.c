typedef struct { char *p; long long n; } S;
extern S g_141426f78;
void sub_140176e10(S *, int);
void sub_140fc0380(void);
int sub_140c71174(void (*)(void));
void sub_14010cfb0(void)
{
    sub_140176e10(&g_141426f78, 0);
    *g_141426f78.p = 0;
    g_141426f78.n = 0;
    sub_140c71174(sub_140fc0380);
}
