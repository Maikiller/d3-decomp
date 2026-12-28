extern char g_1417ff920[];
extern char g_140fe8558[];
extern void d_140fbe170(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103230(void)
{
    f_14072e6b0(g_1417ff920, g_140fe8558);
    atexit(d_140fbe170);
}
