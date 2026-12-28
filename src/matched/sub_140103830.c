extern char g_141800370[];
extern char g_1411006ac[];
extern void d_140fbe570(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103830(void)
{
    f_14072e6b0(g_141800370, g_1411006ac);
    atexit(d_140fbe570);
}
