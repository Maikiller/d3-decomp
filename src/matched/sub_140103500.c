extern char g_1418001e0[];
extern char g_1411006a4[];
extern void d_140fbe350(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103500(void)
{
    f_14072e6b0(g_1418001e0, g_1411006a4);
    atexit(d_140fbe350);
}
