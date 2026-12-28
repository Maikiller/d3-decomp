extern char g_1417ff100[];
extern char g_1411006a4[];
extern void d_140fbdf10(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102ea0(void)
{
    f_14072e6b0(g_1417ff100, g_1411006a4);
    atexit(d_140fbdf10);
}
