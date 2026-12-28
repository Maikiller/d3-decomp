extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413fc220;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417ee3b0[];
extern char g_140fc6ead[];
extern char g_1417ee470[];
extern char g_1417ee530[];
extern char g_1417ee5f0[];
void sub_1400fb960(void)
{
    sub_1401895e0(g_1417ee3b0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417ee470, g_140fc6ead, g_1413fc220, 8, 0, 1);
    sub_1401895e0(g_1417ee530, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417ee5f0, 0, g_1413e0380, 0x10, 0, 0);
}
}
