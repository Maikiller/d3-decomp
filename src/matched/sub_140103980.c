extern char g_1417fef20[];
extern char g_1411006a4[];
extern void d_140fbe650(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103980(void)
{
    f_14072e6b0(g_1417fef20, g_1411006a4);
    atexit(d_140fbe650);
}
