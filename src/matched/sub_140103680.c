extern char g_1417ff2e0[];
extern char g_1411006cc[];
extern void d_140fbe450(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103680(void)
{
    f_14072e6b0(g_1417ff2e0, g_1411006cc);
    atexit(d_140fbe450);
}
