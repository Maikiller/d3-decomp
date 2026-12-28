extern char g_1417087d0[];
extern char g_140fce488[];
extern void d_140fbb360(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_14005da80(void)
{
    f_14072e6b0(g_1417087d0, g_140fce488);
    atexit(d_140fbb360);
}
