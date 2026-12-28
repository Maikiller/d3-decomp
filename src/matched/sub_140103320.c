extern char g_1417ff060[];
extern char g_1411006a4[];
extern void d_140fbe210(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103320(void)
{
    f_14072e6b0(g_1417ff060, g_1411006a4);
    atexit(d_140fbe210);
}
