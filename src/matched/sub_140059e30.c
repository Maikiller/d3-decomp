extern char g_1416f50e0[];
extern char g_1416f50c0[];
extern char g_14107a480[];
extern void d_140fbb1b0(void);
void f_140179760(void *, void *, const void *, int);
int atexit(void (*)(void));

void sub_140059e30(void)
{
    f_140179760(g_1416f50e0, g_1416f50c0, g_14107a480, 0x258);
    atexit(d_140fbb1b0);
}
