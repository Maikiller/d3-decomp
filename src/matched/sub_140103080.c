extern char g_141800690[];
extern char g_141100738[];
extern void d_140fbe050(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103080(void)
{
    f_14072e6b0(g_141800690, g_141100738);
    atexit(d_140fbe050);
}
