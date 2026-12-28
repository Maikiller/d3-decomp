typedef struct { char *p; long long n; } S;
extern S g_14140df70;
void sub_140176e10(S *, int);
void sub_140fbf280(void);
int sub_140c71174(void (*)(void));
void sub_140108a70(void)
{
    sub_140176e10(&g_14140df70, 0);
    *g_14140df70.p = 0;
    g_14140df70.n = 0;
    sub_140c71174(sub_140fbf280);
}
