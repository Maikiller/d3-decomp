extern char g_141800960[];
extern char g_141100724[];
extern void d_140fbe690(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401039e0(void)
{
    f_14072e6b0(g_141800960, g_141100724);
    atexit(d_140fbe690);
}
