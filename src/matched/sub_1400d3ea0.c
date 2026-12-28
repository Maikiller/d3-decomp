extern char g_1417a8830[];
extern char g_1417a8810[];
extern char g_1410c5340[];
extern void d_140fbc8c0(void);
void f_140179300(void *, void *, const void *, char);
int atexit(void (*)(void));

void sub_1400d3ea0(void)
{
    f_140179300(g_1417a8830, g_1417a8810, g_1410c5340, 1);
    atexit(d_140fbc8c0);
}
