extern char g_141800b40[];
extern char g_141100724[];
extern void d_140fbe5d0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401038c0(void)
{
    f_14072e6b0(g_141800b40, g_141100724);
    atexit(d_140fbe5d0);
}
