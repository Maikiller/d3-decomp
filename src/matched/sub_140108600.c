typedef struct { char *p; long long n; } S;
extern S g_14140dbb0;
void sub_140176e10(S *, int);
void sub_140fbefc0(void);
int sub_140c71174(void (*)(void));
void sub_140108600(void)
{
    sub_140176e10(&g_14140dbb0, 0);
    *g_14140dbb0.p = 0;
    g_14140dbb0.n = 0;
    sub_140c71174(sub_140fbefc0);
}
