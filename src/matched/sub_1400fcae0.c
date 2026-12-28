extern char g_1417ee8f0[];
extern void d_140fbd900(void);
void f_1408b3360(void *);
int atexit(void (*)(void));

void sub_1400fcae0(void)
{
    f_1408b3360(g_1417ee8f0);
    atexit(d_140fbd900);
}
