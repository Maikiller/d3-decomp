typedef struct { char *p; long long n; } S;
extern S g_14140dd98;
void sub_140176e10(S *, int);
void sub_140fbf160(void);
int sub_140c71174(void (*)(void));
void sub_1401088a0(void)
{
    sub_140176e10(&g_14140dd98, 0);
    *g_14140dd98.p = 0;
    g_14140dd98.n = 0;
    sub_140c71174(sub_140fbf160);
}
