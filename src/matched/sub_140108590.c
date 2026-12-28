typedef struct { char *p; long long n; } S;
extern S g_14140db88;
void sub_140176e10(S *, int);
void sub_140fbef80(void);
int sub_140c71174(void (*)(void));
void sub_140108590(void)
{
    sub_140176e10(&g_14140db88, 0);
    *g_14140db88.p = 0;
    g_14140db88.n = 0;
    sub_140c71174(sub_140fbef80);
}
