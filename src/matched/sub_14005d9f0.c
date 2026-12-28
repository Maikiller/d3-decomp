extern char g_141708870[];
extern char g_140fd9310[];
extern void d_140fbb300(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_14005d9f0(void)
{
    f_14072e6b0(g_141708870, g_140fd9310);
    atexit(d_140fbb300);
}
