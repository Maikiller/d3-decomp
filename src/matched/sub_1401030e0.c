extern char g_1417ff1f0[];
extern char g_1411006c8[];
extern void d_140fbe090(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401030e0(void)
{
    f_14072e6b0(g_1417ff1f0, g_1411006c8);
    atexit(d_140fbe090);
}
