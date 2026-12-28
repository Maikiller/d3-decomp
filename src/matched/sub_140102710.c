extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141401d00;
extern void *g_1413e0398;
extern void *g_1413e03b8;
extern void *g_1413e0380;
extern char g_1417fdcd0[];
extern char g_140fc6ead[];
extern char g_1417fdd90[];
extern char g_1417fde50[];
extern char g_1417fdf10[];
extern char g_1417fdfd0[];
void sub_140102710(void)
{
    sub_1401895e0(g_1417fdcd0, g_140fc6ead, g_141401d00, 0, 0, 1);
    sub_1401895e0(g_1417fdd90, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_1417fde50, g_140fc6ead, g_1413e03b8, 0xc, 0, 1);
    sub_1401895e0(g_1417fdf10, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_1417fdfd0, 0, g_1413e0380, 0x14, 0, 0);
}
}
