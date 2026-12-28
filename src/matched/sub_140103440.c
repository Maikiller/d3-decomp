extern char g_141800550[];
extern char g_1411006a4[];
extern void d_140fbe2d0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103440(void)
{
    f_14072e6b0(g_141800550, g_1411006a4);
    atexit(d_140fbe2d0);
}
