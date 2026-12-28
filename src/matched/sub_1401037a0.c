extern char g_1417ffc40[];
extern char g_1411006ec[];
extern void d_140fbe510(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401037a0(void)
{
    f_14072e6b0(g_1417ffc40, g_1411006ec);
    atexit(d_140fbe510);
}
