extern char g_1417feca0[];
extern char g_141100688[];
extern void d_140fbdf30(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102ed0(void)
{
    f_14072e6b0(g_1417feca0, g_141100688);
    atexit(d_140fbdf30);
}
