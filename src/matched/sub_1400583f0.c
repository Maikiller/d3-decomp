extern char *g_1413f8008;
extern char *g_1413f8010;
extern char g_140fba8c0;
extern void sub_140176e10(char **, int);
extern void sub_140c71174(void *);

void sub_1400583f0(void)
{
    sub_140176e10(&g_1413f8008, 0);
    *g_1413f8008 = 0;
    g_1413f8010 = 0;
    sub_140c71174(&g_140fba8c0);
}
