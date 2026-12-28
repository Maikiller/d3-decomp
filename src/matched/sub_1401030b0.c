extern char g_1417ff420[];
extern char g_141100698[];
extern void d_140fbe070(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401030b0(void)
{
    f_14072e6b0(g_1417ff420, g_141100698);
    atexit(d_140fbe070);
}
