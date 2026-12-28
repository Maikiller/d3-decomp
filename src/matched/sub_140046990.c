extern char g_1413ef2ac;
extern void sub_1401fe9f0(void *);
extern char g_1413ef2b8;
extern void sub_1406dc070(void *);
extern char g_1413ef2c8;
extern void sub_14017db00(void *);
extern int g_1413ef2e0;
extern char g_140fb9a60;
extern void sub_140c71174(void *);

void sub_140046990(void)
{
    sub_1401fe9f0(&g_1413ef2ac);
    sub_1406dc070(&g_1413ef2b8);
    sub_14017db00(&g_1413ef2c8);
    g_1413ef2e0 = 0xffffffff;
    sub_140c71174(&g_140fb9a60);
}
