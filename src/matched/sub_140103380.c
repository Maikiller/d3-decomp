extern char g_1417ffc90[];
extern char g_14110067c[];
extern void d_140fbe250(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103380(void)
{
    f_14072e6b0(g_1417ffc90, g_14110067c);
    atexit(d_140fbe250);
}
