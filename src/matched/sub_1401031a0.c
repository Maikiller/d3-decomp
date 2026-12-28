extern char g_1417ffba0[];
extern char g_140fe8548[];
extern void d_140fbe110(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401031a0(void)
{
    f_14072e6b0(g_1417ffba0, g_140fe8548);
    atexit(d_140fbe110);
}
