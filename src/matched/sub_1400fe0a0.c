extern char g_1417f1090[];
extern char g_1417f1068[];
extern char g_1410dfa20[];
extern void d_140fbdcb0(void);
void f_1401796f0(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_1400fe0a0(void)
{
    f_1401796f0(g_1417f1090, g_1417f1068, g_1410dfa20, 0);
    atexit(d_140fbdcb0);
}
