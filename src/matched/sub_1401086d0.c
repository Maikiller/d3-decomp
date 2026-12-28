typedef struct { char *p; long long n; } S;
extern S g_14140dc58;
void sub_140176e10(S *, int);
void sub_140fbf060(void);
int sub_140c71174(void (*)(void));
void sub_1401086d0(void)
{
    sub_140176e10(&g_14140dc58, 0);
    *g_14140dc58.p = 0;
    g_14140dc58.n = 0;
    sub_140c71174(sub_140fbf060);
}
