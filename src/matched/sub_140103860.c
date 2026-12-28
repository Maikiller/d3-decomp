extern char g_1418003c0[];
extern char g_141100724[];
extern void d_140fbe590(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103860(void)
{
    f_14072e6b0(g_1418003c0, g_141100724);
    atexit(d_140fbe590);
}
