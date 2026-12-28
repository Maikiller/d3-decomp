extern char g_1417ff600[];
extern char g_14110067c[];
extern void d_140fbe130(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401031d0(void)
{
    f_14072e6b0(g_1417ff600, g_14110067c);
    atexit(d_140fbe130);
}
