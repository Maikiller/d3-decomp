extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1414093d8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417ecc70[];
extern char g_140fc6ead[];
extern char g_1417ecd30[];
extern char g_1417ecdf0[];
extern char g_1417eceb0[];
void sub_1400fa770(void)
{
    sub_1401895e0(g_1417ecc70, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417ecd30, g_140fc6ead, g_1414093d8, 8, 0, 1);
    sub_1401895e0(g_1417ecdf0, g_140fc6ead, g_1413e0398, 0x12b8, 0, 1);
    sub_1401895e0(g_1417eceb0, 0, g_1413e0380, 0x12bc, 0, 0);
}
}
