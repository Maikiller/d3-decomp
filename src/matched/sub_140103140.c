extern char g_141800780[];
extern char g_141100740[];
extern void d_140fbe0d0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103140(void)
{
    f_14072e6b0(g_141800780, g_141100740);
    atexit(d_140fbe0d0);
}
