extern char g_1417ff790[];
extern char g_1411006d0[];
extern void d_140fbe010(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103020(void)
{
    f_14072e6b0(g_1417ff790, g_1411006d0);
    atexit(d_140fbe010);
}
