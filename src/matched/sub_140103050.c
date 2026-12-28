extern char g_1418005f0[];
extern char g_140fe8570[];
extern void d_140fbe030(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103050(void)
{
    f_14072e6b0(g_1418005f0, g_140fe8570);
    atexit(d_140fbe030);
}
