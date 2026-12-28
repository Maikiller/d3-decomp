typedef struct { char *p; long long n; } S;
extern S g_141426db8;
void sub_140176e10(S *, int);
void sub_140fc0230(void);
int sub_140c71174(void (*)(void));
void sub_14010ccd0(void)
{
    sub_140176e10(&g_141426db8, 0);
    *g_141426db8.p = 0;
    g_141426db8.n = 0;
    sub_140c71174(sub_140fc0230);
}
