extern char g_1417febb0[];
extern char g_141100684[];
extern void d_140fbe1b0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103290(void)
{
    f_14072e6b0(g_1417febb0, g_141100684);
    atexit(d_140fbe1b0);
}
