extern char g_1417fecf0[];
extern char g_14105f444[];
extern void d_140fbded0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102e40(void)
{
    f_14072e6b0(g_1417fecf0, g_14105f444);
    atexit(d_140fbded0);
}
