extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413fc220;
extern void *g_1413e0380;
extern char g_1417a1dd0[];
extern char g_140fc6ead[];
extern char g_1417a1e90[];
extern char g_1417a1f50[];
extern char g_1417a2010[];
void sub_1400c9dc0(void)
{
    sub_1401895e0(g_1417a1dd0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417a1e90, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417a1f50, g_140fc6ead, g_1413fc220, 0xc, 0, 1);
    sub_1401895e0(g_1417a2010, 0, g_1413e0380, 0x10, 0, 0);
}
}
