extern char g_1416f5190[];
extern char g_1416f50c0[];
extern char g_14107a490[];
extern void d_140fbb1c0(void);
void f_1401796f0(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_140059e70(void)
{
    f_1401796f0(g_1416f5190, g_1416f50c0, g_14107a490, 0);
    atexit(d_140fbb1c0);
}
