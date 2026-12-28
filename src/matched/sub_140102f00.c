extern char g_141800140[];
extern char g_140fe8548[];
extern void d_140fbdf50(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140102f00(void)
{
    f_14072e6b0(g_141800140, g_140fe8548);
    atexit(d_140fbdf50);
}
