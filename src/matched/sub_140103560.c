extern char g_1418000f0[];
extern char g_140fe8548[];
extern void d_140fbe390(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103560(void)
{
    f_14072e6b0(g_1418000f0, g_140fe8548);
    atexit(d_140fbe390);
}
