extern char g_1417ff6a0[];
extern char g_1411006cc[];
extern void d_140fbdfd0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102fc0(void)
{
    f_14072e6b0(g_1417ff6a0, g_1411006cc);
    atexit(d_140fbdfd0);
}
