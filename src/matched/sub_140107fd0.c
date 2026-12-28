extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141807710[];
extern char g_140fc6ead[];
extern char g_1418077d0[];
extern char g_141807890[];
extern char g_141807950[];
extern char g_141807a10[];
void sub_140107fd0(void)
{
    sub_1401895e0(g_141807710, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1418077d0, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141807890, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_141807950, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141807a10, 0, g_1413e0380, 0x14, 0, 0);
}
}
