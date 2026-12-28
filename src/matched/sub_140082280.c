extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_14175c790[];
extern char g_140fc6ead[];
extern char g_14175c850[];
extern char g_14175c910[];
extern char g_14175c9d0[];
extern char g_14175ca90[];
extern char g_14175cb50[];
void sub_140082280(void)
{
    sub_1401895e0(g_14175c790, g_140fc6ead, g_1413e0398, 0, 0, 1);
    sub_1401895e0(g_14175c850, g_140fc6ead, g_1413e0398, 4, 0, 1);
    sub_1401895e0(g_14175c910, g_140fc6ead, g_1413e0398, 8, 0, 1);
    sub_1401895e0(g_14175c9d0, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_14175ca90, g_140fc6ead, g_1413e0398, 0x10, 0, 1);
    sub_1401895e0(g_14175cb50, 0, g_1413e0380, 0x14, 0, 0);
}
}
