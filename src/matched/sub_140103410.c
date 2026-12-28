extern char g_1418005a0[];
extern char g_14110072c[];
extern void d_140fbe2b0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103410(void)
{
    f_14072e6b0(g_1418005a0, g_14110072c);
    atexit(d_140fbe2b0);
}
