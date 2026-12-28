extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141713580[];
extern char g_140fc6ead[];
extern char g_141713640[];
extern char g_141713700[];
extern char g_1417137c0[];
extern char g_141713880[];
void sub_1400635c0(void)
{
    sub_1401895e0(g_141713580, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_141713640, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_141713700, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417137c0, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_141713880, 0, g_1413e0380, 0x14, 0, 0);
}
}
