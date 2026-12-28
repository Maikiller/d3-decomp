extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417e5ce0[];
extern char g_140fc6ead[];
extern char g_1417e5da0[];
extern char g_1417e5e60[];
extern char g_1417e5f20[];
extern char g_1417e5fe0[];
void sub_1400e4520(void)
{
    sub_1401895e0(g_1417e5ce0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e5da0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417e5e60, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417e5f20, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417e5fe0, 0, g_1413e0380, 0x14, 0, 0);
}
}
