extern char g_1417ff880[];
extern char g_1411006ac[];
extern void d_140fbe750(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103b00(void)
{
    f_14072e6b0(g_1417ff880, g_1411006ac);
    atexit(d_140fbe750);
}
