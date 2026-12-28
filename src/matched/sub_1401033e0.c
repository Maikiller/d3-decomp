extern char g_1417ffa10[];
extern char g_1411006e8[];
extern void d_140fbe290(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_1401033e0(void)
{
    f_14072e6b0(g_1417ffa10, g_1411006e8);
    atexit(d_140fbe290);
}
