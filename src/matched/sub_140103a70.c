extern char g_1417feed0[];
extern char g_14110067c[];
extern void d_140fbe6f0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103a70(void)
{
    f_14072e6b0(g_1417feed0, g_14110067c);
    atexit(d_140fbe6f0);
}
