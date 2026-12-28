extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e0370;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417a4dd0[];
extern char g_140fc6ead[];
extern char g_1417a4e90[];
extern char g_1417a4f50[];
void sub_1400cb310(void)
{
    sub_1401895e0(g_1417a4dd0, g_140fc6ead, g_1413e0370, 0, 0, 1);
    sub_1401895e0(g_1417a4e90, g_140fc6ead, g_1413e0398, 0xc, 0, 1);
    sub_1401895e0(g_1417a4f50, 0, g_1413e0380, 0x10, 0, 0);
}
}
