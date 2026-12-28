extern char *g_1413f84f8;
extern char *g_1413f8500;
extern char g_140fbaa60;
extern void sub_140176e10(char **, int);
extern void sub_140c71174(void *);

void sub_140058a20(void)
{
    sub_140176e10(&g_1413f84f8, 0);
    *g_1413f84f8 = 0;
    g_1413f8500 = 0;
    sub_140c71174(&g_140fbaa60);
}
