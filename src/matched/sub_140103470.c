extern char g_141800500[];
extern char g_141100728[];
extern void d_140fbe2f0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103470(void)
{
    f_14072e6b0(g_141800500, g_141100728);
    atexit(d_140fbe2f0);
}
