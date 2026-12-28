extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0368;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_141860ef0[];
extern char g_140fc6ead[];
extern char g_141860fb0[];
extern char g_141861070[];
void sub_14010a5d0(void)
{
    sub_1401895e0(g_141860ef0, g_140fc6ead, g_1413e0368, 0, 0, 1);
    sub_1401895e0(g_141860fb0, g_140fc6ead, g_1413e03b8, 8, 0, 1);
    sub_1401895e0(g_141861070, 0, g_1413e0380, 0xc, 0, 0);
}
}
