extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417a1950[];
extern char g_140fc6ead[];
extern char g_1417a1a10[];
extern char g_1417a1ad0[];
extern char g_1417a1b90[];
extern char g_1417a1c50[];
extern char g_1417a1d10[];
void sub_1400c9890(void)
{
    sub_1401895e0(g_1417a1950, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417a1a10, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417a1ad0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417a1b90, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417a1c50, g_140fc6ead, g_1413e0398, 0x14, 0, 1);
    sub_1401895e0(g_1417a1d10, 0, g_1413e0380, 0x18, 0, 0);
}
}
