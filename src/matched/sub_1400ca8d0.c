extern char g_1417a3a30[];
extern char g_1417a3a10[];
extern char g_1410be498[];
extern void d_140fbc2e0(void);
void f_1401796f0(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_1400ca8d0(void)
{
    f_1401796f0(g_1417a3a30, g_1417a3a10, g_1410be498, 0x5);
    atexit(d_140fbc2e0);
}
