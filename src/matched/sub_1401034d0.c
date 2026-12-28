extern char g_1418004b0[];
extern char g_1411006ac[];
extern void d_140fbe330(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401034d0(void)
{
    f_14072e6b0(g_1418004b0, g_1411006ac);
    atexit(d_140fbe330);
}
