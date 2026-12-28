extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413fc220;
extern void *g_1413e0380;
extern char g_1417a1590[];
extern char g_140fc6ead[];
extern char g_1417a1650[];
extern char g_1417a1710[];
extern char g_1417a17d0[];
extern char g_1417a1890[];
void sub_1400c99a0(void)
{
    sub_1401895e0(g_1417a1590, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417a1650, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417a1710, g_140fc6ead, g_1413fc220, 0xc, 0, 1);
    sub_1401895e0(g_1417a17d0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417a1890, 0, g_1413e0380, 0x14, 0, 0);
}
}
