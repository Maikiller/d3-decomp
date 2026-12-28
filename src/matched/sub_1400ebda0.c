extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417e4960[];
extern char g_140fc6ead[];
extern char g_1417e4a20[];
extern char g_1417e4ae0[];
extern char g_1417e4ba0[];
extern char g_1417e4c60[];
void sub_1400ebda0(void)
{
    sub_1401895e0(g_1417e4960, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e4a20, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417e4ae0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417e4ba0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417e4c60, 0, g_1413e0380, 0x14, 0, 0);
}
}
