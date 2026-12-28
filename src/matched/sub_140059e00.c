extern char g_1416f50c0[];
extern char g_140fd2e7c[];
extern void d_140fbb1a0(void);
void f_140179520(void *, const char *, int);
int atexit(void (*)(void));

void sub_140059e00(void)
{
    f_140179520(g_1416f50c0, g_140fd2e7c, 0);
    atexit(d_140fbb1a0);
}
