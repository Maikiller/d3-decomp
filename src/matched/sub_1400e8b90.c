extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413fc1f0;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417e2ce0[];
extern char g_140fc6ead[];
extern char g_1417e2da0[];
extern char g_1417e2e60[];
extern char g_1417e2f20[];
void sub_1400e8b90(void)
{
    sub_1401895e0(g_1417e2ce0, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e2da0, g_140fc6ead, g_1413fc1f0, 8, 0, 1);
    sub_1401895e0(g_1417e2e60, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417e2f20, 0, g_1413e0380, 0x10, 0, 0);
}
}
