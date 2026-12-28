extern char g_1417ffbf0[];
extern char g_141100698[];
extern void d_140fbe0f0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103170(void)
{
    f_14072e6b0(g_1417ffbf0, g_141100698);
    atexit(d_140fbe0f0);
}
