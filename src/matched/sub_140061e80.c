extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413fd288;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_141711600[];
extern char g_140fc6ead[];
extern char g_1417116c0[];
extern char g_141711780[];
extern char g_141711840[];
void sub_140061e80(void)
{
    sub_1401895e0(g_141711600, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417116c0, g_140fc6ead, g_1413fd288, 8, 0, 1);
    sub_1401895e0(g_141711780, g_140fc6ead, g_1413e0398, 0x47d4, 0, 1);
    sub_1401895e0(g_141711840, 0, g_1413e0380, 0x47d8, 0, 0);
}
}
