typedef struct { char *p; long long n; } S;
extern S g_14140db60;
void sub_140176e10(S *, int);
void sub_140fbef60(void);
int sub_140c71174(void (*)(void));
void sub_140108550(void)
{
    sub_140176e10(&g_14140db60, 0);
    *g_14140db60.p = 0;
    g_14140db60.n = 0;
    sub_140c71174(sub_140fbef60);
}
