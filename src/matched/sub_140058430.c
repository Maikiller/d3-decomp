extern char *g_1413f8030;
extern char *g_1413f8038;
extern char g_140fba8e0;
extern void sub_140176e10(char **, int);
extern void sub_140c71174(void *);

void sub_140058430(void)
{
    sub_140176e10(&g_1413f8030, 0);
    *g_1413f8030 = 0;
    g_1413f8038 = 0;
    sub_140c71174(&g_140fba8e0);
}
