extern char g_1418007d0[];
extern char g_141100748[];
extern void d_140fbe0b0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103110(void)
{
    f_14072e6b0(g_1418007d0, g_141100748);
    atexit(d_140fbe0b0);
}
