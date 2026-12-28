typedef struct { char *p; long long n; } S;
extern S g_14140dfd8;
void sub_140176e10(S *, int);
void sub_140fbf2c0(void);
int sub_140c71174(void (*)(void));
void sub_140108df0(void)
{
    sub_140176e10(&g_14140dfd8, 0);
    *g_14140dfd8.p = 0;
    g_14140dfd8.n = 0;
    sub_140c71174(sub_140fbf2c0);
}
