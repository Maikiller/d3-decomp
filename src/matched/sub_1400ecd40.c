extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417c5a60[];
extern char g_140fc6ead[];
extern char g_1417c5b20[];
extern char g_1417c5be0[];
extern char g_1417c5ca0[];
extern char g_1417c5d60[];
void sub_1400ecd40(void)
{
    sub_1401895e0(g_1417c5a60, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417c5b20, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417c5be0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417c5ca0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417c5d60, 0, g_1413e0380, 0x14, 0, 0);
}
}
