extern char g_141708780[];
extern char g_140fc6ead[];
extern void d_140fbb320(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_14005da20(void)
{
    f_14072e6b0(g_141708780, g_140fc6ead);
    atexit(d_140fbb320);
}
