typedef struct { char *p; long long n; } S;
extern S g_14140de38;
void sub_140176e10(S *, int);
void sub_140fbf1f0(void);
int sub_140c71174(void (*)(void));
void sub_140108970(void)
{
    sub_140176e10(&g_14140de38, 0);
    *g_14140de38.p = 0;
    g_14140de38.n = 0;
    sub_140c71174(sub_140fbf1f0);
}
