typedef struct { char *p; long long n; } S;
extern S g_14140dc08;
void sub_140176e10(S *, int);
void sub_140fbeff0(void);
int sub_140c71174(void (*)(void));
void sub_140108640(void)
{
    sub_140176e10(&g_14140dc08, 0);
    *g_14140dc08.p = 0;
    g_14140dc08.n = 0;
    sub_140c71174(sub_140fbeff0);
}
