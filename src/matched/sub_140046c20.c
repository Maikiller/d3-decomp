extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413ef838;
extern void *g_1413e0380;
extern char g_14167b9e0[];
extern char g_140fc6ead[];
extern char g_14167baa0[];
extern char g_14167bb60[];
extern char g_14167bc20[];
void sub_140046c20(void)
{
    sub_1401895e0(g_14167b9e0, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_14167baa0, g_140fc6ead, g_1413e0398, 4, 0, 0);
    sub_1401895e0(g_14167bb60, g_140fc6ead, g_1413ef838, 8, 0, 1);
    sub_1401895e0(g_14167bc20, 0, g_1413e0380, 0xa0, 0, 0);
}
}
