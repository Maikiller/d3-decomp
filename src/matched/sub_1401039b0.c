extern char g_141800910[];
extern char g_141100704[];
extern void d_140fbe670(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401039b0(void)
{
    f_14072e6b0(g_141800910, g_141100704);
    atexit(d_140fbe670);
}
