extern char g_1417fefc0[];
extern char g_1411006b0[];
extern void d_140fbe610(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103920(void)
{
    f_14072e6b0(g_1417fefc0, g_1411006b0);
    atexit(d_140fbe610);
}
