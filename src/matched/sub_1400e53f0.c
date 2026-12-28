extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_1417e1660[];
extern char g_140fc6ead[];
extern char g_1417e1720[];
extern char g_1417e17e0[];
extern char g_1417e18a0[];
void sub_1400e53f0(void)
{
    sub_1401895e0(g_1417e1660, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e1720, g_140fc6ead, g_1413e03b8, 8, 0, 1);
    sub_1401895e0(g_1417e17e0, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_1417e18a0, 0, g_1413e0380, 0x10, 0, 0);
}
}
