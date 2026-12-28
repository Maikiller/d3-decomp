extern char g_1417feb10[];
extern char g_1410a3668[];
extern void d_140fbdef0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102e70(void)
{
    f_14072e6b0(g_1417feb10, g_1410a3668);
    atexit(d_140fbdef0);
}
