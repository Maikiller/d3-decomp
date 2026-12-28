extern char g_1417ffa60[];
extern char g_1411006ac[];
extern void d_140fbe310(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401034a0(void)
{
    f_14072e6b0(g_1417ffa60, g_1411006ac);
    atexit(d_140fbe310);
}
