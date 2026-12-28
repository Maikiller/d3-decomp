typedef struct { char *p; long long n; } S;
extern S g_14140df48;
void sub_140176e10(S *, int);
void sub_140fbf250(void);
int sub_140c71174(void (*)(void));
void sub_140108a30(void)
{
    sub_140176e10(&g_14140df48, 0);
    *g_14140df48.p = 0;
    g_14140df48.n = 0;
    sub_140c71174(sub_140fbf250);
}
