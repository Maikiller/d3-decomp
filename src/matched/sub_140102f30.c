extern char g_1417ff7e0[];
extern char g_1411006d0[];
extern void d_140fbdf70(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102f30(void)
{
    f_14072e6b0(g_1417ff7e0, g_1411006d0);
    atexit(d_140fbdf70);
}
