extern void sub_140112050(char *, int, char *, char *, int, int);
extern void sub_140112f20(void *);
extern char g_14103a930;
extern int g_14162830c;
extern char g_140251fb0;
extern void * g_141628310;

void sub_14024ebc0(void)
{
    g_14162830c = 0;
    sub_140112050(&g_140251fb0, 0, (char *)&g_141628310, &g_14103a930, 1, 0x8000);
    sub_140112f20(g_141628310);
}
