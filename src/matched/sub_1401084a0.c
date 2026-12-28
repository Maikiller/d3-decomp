typedef struct { char *p; long long n; } S;
extern S g_14140db08;
void sub_140176e10(S *, int);
void sub_140fbee40(void);
int sub_140c71174(void (*)(void));
void sub_1401084a0(void)
{
    sub_140176e10(&g_14140db08, 0);
    *g_14140db08.p = 0;
    g_14140db08.n = 0;
    sub_140c71174(sub_140fbee40);
}
