extern char g_1417a0e58[];
extern char g_1410819d0[];
extern void d_140fbc200(void);
void f_140179520(void *, const char *, int);
int atexit(void (*)(void));

void sub_1400c9620(void)
{
    f_140179520(g_1417a0e58, g_1410819d0, 0);
    atexit(d_140fbc200);
}
