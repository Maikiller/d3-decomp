extern char g_1417f1068[];
extern char g_1410dfa08[];
extern void d_140fbdca0(void);
void f_140179520(void *, const char *, int);
int atexit(void (*)(void));

void sub_1400fe070(void)
{
    f_140179520(g_1417f1068, g_1410dfa08, 0);
    atexit(d_140fbdca0);
}
