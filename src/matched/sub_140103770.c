extern char g_1417ffd30[];
extern char g_1411006fc[];
extern void d_140fbe4f0(void);
void f_14072e6b0(void *, const char *);
int atexit(void (*)(void));

void sub_140103770(void)
{
    f_14072e6b0(g_1417ffd30, g_1411006fc);
    atexit(d_140fbe4f0);
}
