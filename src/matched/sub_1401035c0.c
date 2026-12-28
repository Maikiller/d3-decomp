extern char g_1417fed40[];
extern char g_140fe8544[];
extern void d_140fbe3d0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401035c0(void)
{
    f_14072e6b0(g_1417fed40, g_140fe8544);
    atexit(d_140fbe3d0);
}
