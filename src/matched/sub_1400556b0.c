extern char g_1416e1c98;
extern void sub_1405a3930(void *);
extern char g_1416e4040;
extern int g_1416e1c10;
extern char g_1416e1c14;
extern void sub_140175490(void *, int);

void sub_1400556b0(void)
{
    sub_1405a3930(&g_1416e1c98);
    sub_1405a3930(&g_1416e4040);
    g_1416e1c10 = 0xffffffff;
    sub_140175490(&g_1416e1c14, 0x80);
}
