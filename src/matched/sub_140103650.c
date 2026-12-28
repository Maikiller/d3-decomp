extern char g_141800730[];
extern char g_141100684[];
extern void d_140fbe430(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103650(void)
{
    f_14072e6b0(g_141800730, g_141100684);
    atexit(d_140fbe430);
}
