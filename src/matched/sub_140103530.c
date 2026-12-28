extern char g_141800190[];
extern char g_141100714[];
extern void d_140fbe370(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103530(void)
{
    f_14072e6b0(g_141800190, g_141100714);
    atexit(d_140fbe370);
}
