extern char g_1417ff560[];
extern char g_1411006e0[];
extern void d_140fbe6d0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103a40(void)
{
    f_14072e6b0(g_1417ff560, g_1411006e0);
    atexit(d_140fbe6d0);
}
