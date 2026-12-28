extern char g_141800050[];
extern char g_141100698[];
extern void d_140fbe730(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103ad0(void)
{
    f_14072e6b0(g_141800050, g_141100698);
    atexit(d_140fbe730);
}
