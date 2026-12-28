extern char g_141800b90[];
extern char g_1411006ac[];
extern void d_140fbe5f0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401038f0(void)
{
    f_14072e6b0(g_141800b90, g_1411006ac);
    atexit(d_140fbe5f0);
}
