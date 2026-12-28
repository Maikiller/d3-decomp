extern char g_141800640[];
extern char g_140fe8548[];
extern void d_140fbe710(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103aa0(void)
{
    f_14072e6b0(g_141800640, g_140fe8548);
    atexit(d_140fbe710);
}
