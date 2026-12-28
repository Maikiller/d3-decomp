typedef struct { char *p; long long n; } S;
extern S g_14140dce8;
void sub_140176e10(S *, int);
void sub_140fbf0e0(void);
int sub_140c71174(void (*)(void));
void sub_1401087a0(void)
{
    sub_140176e10(&g_14140dce8, 0);
    *g_14140dce8.p = 0;
    g_14140dce8.n = 0;
    sub_140c71174(sub_140fbf0e0);
}
