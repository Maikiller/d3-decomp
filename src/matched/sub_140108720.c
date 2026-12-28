typedef struct { char *p; long long n; } S;
extern S g_14140dc90;
void sub_140176e10(S *, int);
void sub_140fbf0a0(void);
int sub_140c71174(void (*)(void));
void sub_140108720(void)
{
    sub_140176e10(&g_14140dc90, 0);
    *g_14140dc90.p = 0;
    g_14140dc90.n = 0;
    sub_140c71174(sub_140fbf0a0);
}
