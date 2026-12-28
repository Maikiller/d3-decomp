extern char g_141765640[];
extern char g_1410a06e8[];
extern void d_140fbbd00(void);
void f_140179520(void *, const char *, int);
int atexit(void (*)(void));

void sub_14008dc30(void)
{
    f_140179520(g_141765640, g_1410a06e8, 0);
    atexit(d_140fbbd00);
}
