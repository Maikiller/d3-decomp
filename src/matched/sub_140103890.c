extern char g_1417ff150[];
extern char g_1411006b8[];
extern void d_140fbe5b0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103890(void)
{
    f_14072e6b0(g_1417ff150, g_1411006b8);
    atexit(d_140fbe5b0);
}
