extern char g_1417ff0b0[];
extern char g_1411006a4[];
extern void d_140fbe3f0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401035f0(void)
{
    f_14072e6b0(g_1417ff0b0, g_1411006a4);
    atexit(d_140fbe3f0);
}
