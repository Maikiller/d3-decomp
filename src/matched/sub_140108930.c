typedef struct { char *p; long long n; } S;
extern S g_14140de10;
void sub_140176e10(S *, int);
void sub_140fbf1d0(void);
int sub_140c71174(void (*)(void));
void sub_140108930(void)
{
    sub_140176e10(&g_14140de10, 0);
    *g_14140de10.p = 0;
    g_14140de10.n = 0;
    sub_140c71174(sub_140fbf1d0);
}
