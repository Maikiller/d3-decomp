extern char g_1417a3a10[];
extern char g_140fd2930[];
extern void d_140fbc2d0(void);
void f_140179520(void *, const char *, int);
int atexit(void (*)(void));

void sub_1400ca8a0(void)
{
    f_140179520(g_1417a3a10, g_140fd2930, 0);
    atexit(d_140fbc2d0);
}
