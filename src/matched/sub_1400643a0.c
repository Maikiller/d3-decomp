extern char g_141713f40[];
extern char g_140fd3218[];
extern void d_140fbb7b0(void);
void f_140179520(void *, const char *, int);
int atexit(void (*)(void));

void sub_1400643a0(void)
{
    f_140179520(g_141713f40, g_140fd3218, 0);
    atexit(d_140fbb7b0);
}
