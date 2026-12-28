extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413e0370;
extern void *g_1413e0398;
extern void *g_1413fc1f0;
extern void *g_1413e0380;
extern char g_1417ccf60[];
extern char g_140fc6ead[];
extern char g_1417cd020[];
extern char g_1417cd0e0[];
extern char g_1417cd1a0[];
extern char g_1417cd260[];
void sub_1400ee440(void)
{
    sub_1401895e0(g_1417ccf60, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417cd020, g_140fc6ead, g_1413e0370, 8, 0, 1);
    sub_1401895e0(g_1417cd0e0, g_140fc6ead, g_1413e0398, 0x14, 0, 1);
    sub_1401895e0(g_1417cd1a0, g_140fc6ead, g_1413fc1f0, 0x18, 0, 1);
    sub_1401895e0(g_1417cd260, 0, g_1413e0380, 0x1c, 0, 0);
}
}
