extern char g_1418009b0[];
extern char g_140fe8558[];
extern void d_140fbe6b0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103a10(void)
{
    f_14072e6b0(g_1418009b0, g_140fe8558);
    atexit(d_140fbe6b0);
}
