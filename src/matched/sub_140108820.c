typedef struct { char *p; long long n; } S;
extern S g_14140dd48;
void sub_140176e10(S *, int);
void sub_140fbf120(void);
int sub_140c71174(void (*)(void));
void sub_140108820(void)
{
    sub_140176e10(&g_14140dd48, 0);
    *g_14140dd48.p = 0;
    g_14140dd48.n = 0;
    sub_140c71174(sub_140fbf120);
}
