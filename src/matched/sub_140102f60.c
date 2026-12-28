extern char g_1417ff290[];
extern char g_140fe8558[];
extern void d_140fbdf90(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102f60(void)
{
    f_14072e6b0(g_1417ff290, g_140fe8558);
    atexit(d_140fbdf90);
}
