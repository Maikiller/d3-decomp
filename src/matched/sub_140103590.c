extern char g_1417fed90[];
extern char g_140fe8570[];
extern void d_140fbe3b0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103590(void)
{
    f_14072e6b0(g_1417fed90, g_140fe8570);
    atexit(d_140fbe3b0);
}
