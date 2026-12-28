extern char g_141765660[];
extern char g_141765640[];
extern char g_1410a06f8[];
extern void d_140fbbd10(void);
void f_140179760(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_14008dc60(void)
{
    f_140179760(g_141765660, g_141765640, g_1410a06f8, 0);
    atexit(d_140fbbd10);
}
