typedef struct { char *p; long long n; } S;
extern S g_14140dfa8;
void sub_140176e10(S *, int);
void sub_140fbf2a0(void);
int sub_140c71174(void (*)(void));
void sub_140108db0(void)
{
    sub_140176e10(&g_14140dfa8, 0);
    *g_14140dfa8.p = 0;
    g_14140dfa8.n = 0;
    sub_140c71174(sub_140fbf2a0);
}
