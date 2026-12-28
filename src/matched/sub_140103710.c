extern char g_1417ffdd0[];
extern char g_14110069c[];
extern void d_140fbe4b0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103710(void)
{
    f_14072e6b0(g_1417ffdd0, g_14110069c);
    atexit(d_140fbe4b0);
}
