extern void (*g_141642fc0)(int, int);
extern int sub_14027e070(void);

int sub_14027e020(void)
{
    if (g_141642fc0) {
        g_141642fc0(0, 0);
        return 1;
    }
    return sub_14027e070();
}
