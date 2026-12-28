extern char g_141800820[];
extern char g_141100704[];
extern void d_140fbe550(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103800(void)
{
    f_14072e6b0(g_141800820, g_141100704);
    atexit(d_140fbe550);
}
