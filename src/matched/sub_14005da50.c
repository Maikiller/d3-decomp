extern char g_141708820[];
extern char g_140fe84b8[];
extern void d_140fbb340(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_14005da50(void)
{
    f_14072e6b0(g_141708820, g_140fe84b8);
    atexit(d_140fbb340);
}
