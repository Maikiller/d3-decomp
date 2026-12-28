extern char *g_1413f8250;
extern char *g_1413f8258;
extern char g_140fba9c0;
extern void sub_140176e10(char **, int);
extern void sub_140c71174(void *);

void sub_1400586a0(void)
{
    sub_140176e10(&g_1413f8250, 0);
    *g_1413f8250 = 0;
    g_1413f8258 = 0;
    sub_140c71174(&g_140fba9c0);
}
