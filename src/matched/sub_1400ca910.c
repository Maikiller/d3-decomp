extern char g_1417a3ae0[];
extern char g_1417a3a10[];
extern char g_1410bb3b0[];
extern void d_140fbc2f0(void);
void f_1401796f0(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_1400ca910(void)
{
    f_1401796f0(g_1417a3ae0, g_1417a3a10, g_1410bb3b0, 0xa);
    atexit(d_140fbc2f0);
}
