extern char g_1417a0e80[];
extern char g_1417a0e58[];
extern char g_1410bb3b0[];
extern void d_140fbc210(void);
void f_1401796f0(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_1400c9650(void)
{
    f_1401796f0(g_1417a0e80, g_1417a0e58, g_1410bb3b0, 0xa);
    atexit(d_140fbc210);
}
