extern char g_1417ffd80[];
extern char g_141100704[];
extern void d_140fbe4d0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103740(void)
{
    f_14072e6b0(g_1417ffd80, g_141100704);
    atexit(d_140fbe4d0);
}
