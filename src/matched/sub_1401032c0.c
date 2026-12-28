extern char g_1417ff010[];
extern char g_1411006a4[];
extern void d_140fbe1d0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401032c0(void)
{
    f_14072e6b0(g_1417ff010, g_1411006a4);
    atexit(d_140fbe1d0);
}
