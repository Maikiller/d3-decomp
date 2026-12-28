extern "C" {
void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern void *g_141405370;
extern void *g_1413fc1f0;
extern void *g_1413e0380;
extern char g_1417c6720[];
extern char g_140fc6ead[];
extern char g_1417c67e0[];
extern char g_1417c68a0[];
void sub_1400ef230(void)
{
    sub_1401895e0(g_1417c6720, g_140fc6ead, g_141405370, 0, 0, 1);
    sub_1401895e0(g_1417c67e0, g_140fc6ead, g_1413fc1f0, 8, 0, 1);
    sub_1401895e0(g_1417c68a0, 0, g_1413e0380, 0xc, 0, 0);
}
}
