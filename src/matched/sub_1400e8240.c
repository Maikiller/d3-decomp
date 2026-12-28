extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e03a8;
extern void *g_1413e0380;
extern char g_1417e7c60[];
extern char g_140fc6ead[];
extern char g_1417e7d20[];
extern char g_1417e7de0[];
extern char g_1417e7ea0[];
extern char g_1417e7f60[];
void sub_1400e8240(void)
{
    sub_1401895e0(g_1417e7c60, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417e7d20, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417e7de0, g_140fc6ead, g_1413e03a8, 0x10, 0, 1);
    sub_1401895e0(g_1417e7ea0, g_140fc6ead, g_1413e03a8, 0x18, 0, 1);
    sub_1401895e0(g_1417e7f60, 0, g_1413e0380, 0x20, 0, 0);
}
}
