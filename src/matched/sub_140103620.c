extern char g_1418006e0[];
extern char g_141100704[];
extern void d_140fbe410(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103620(void)
{
    f_14072e6b0(g_1418006e0, g_141100704);
    atexit(d_140fbe410);
}
