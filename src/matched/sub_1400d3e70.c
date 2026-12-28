extern char g_1417a8810[];
extern char g_14107a300[];
extern void d_140fbc8b0(void);
void f_140179520(void *, const char *, int);
int atexit(void (*)(void));

void sub_1400d3e70(void)
{
    f_140179520(g_1417a8810, g_14107a300, 0);
    atexit(d_140fbc8b0);
}
