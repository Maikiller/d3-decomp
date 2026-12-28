extern char g_1417fee80[];
extern char g_14110069c[];
extern void d_140fbe530(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401037d0(void)
{
    f_14072e6b0(g_1417fee80, g_14110069c);
    atexit(d_140fbe530);
}
