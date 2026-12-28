extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413fc220;
extern void *g_1413e0380;
extern char g_1417a23d0[];
extern char g_140fc6ead[];
extern char g_1417a2490[];
extern char g_1417a2550[];
extern char g_1417a2610[];
void sub_1400c9d00(void)
{
    sub_1401895e0(g_1417a23d0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417a2490, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417a2550, g_140fc6ead, g_1413fc220, 0xc, 0, 1);
    sub_1401895e0(g_1417a2610, 0, g_1413e0380, 0x10, 0, 0);
}
}
