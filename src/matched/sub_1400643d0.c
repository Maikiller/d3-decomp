extern char g_141713f60[];
extern char g_141713f40[];
extern char g_14109b700[];
extern void d_140fbb7c0(void);
void f_1401796f0(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_1400643d0(void)
{
    f_1401796f0(g_141713f60, g_141713f40, g_14109b700, 0x320);
    atexit(d_140fbb7c0);
}
