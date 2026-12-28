extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_1413e03b8;
extern void *g_1413e0398;
extern void *g_1413e0380;
extern char g_1417a5010[];
extern char g_140fc6ead[];
extern char g_1417a50d0[];
extern char g_1417a5190[];
void sub_1400cb5e0(void)
{
    sub_1401895e0(g_1417a5010, g_140fc6ead, g_1413e03b8, 0, 0, 1);
    sub_1401895e0(g_1417a50d0, g_140fc6ead, g_1413e0398, 4, 0, 1);
    sub_1401895e0(g_1417a5190, 0, g_1413e0380, 8, 0, 0);
}
}
