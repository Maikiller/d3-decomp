extern char g_1417ff650[];
extern char g_1411006a4[];
extern void d_140fbdff0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102ff0(void)
{
    f_14072e6b0(g_1417ff650, g_1411006a4);
    atexit(d_140fbdff0);
}
