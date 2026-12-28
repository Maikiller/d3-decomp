extern char g_1417ff6f0[];
extern char g_1411006ac[];
extern void d_140fbdfb0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102f90(void)
{
    f_14072e6b0(g_1417ff6f0, g_1411006ac);
    atexit(d_140fbdfb0);
}
